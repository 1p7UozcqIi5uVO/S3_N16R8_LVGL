#include "scroll_bar.h"

/*********************
 *      INCLUDES
 *********************/

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

static void scroll_bar_scroll_cb(lv_event_t * e);
static void scroll_bar_destory_cb(lv_event_t * e);

/**
 * @brief 滚动条回正定时器回调函数
 * @param timer 定时器对象指针
 * @note 功能说明:
 *       1. 当用户停止滚动后,自动将选中项滚动到视图中心
 *       2. 使用动画效果滚动(LV_ANIM_ON)
 *       3. 回正完成后暂停定时器,避免重复执行
 */
static void scroll_bar_timer_cb(lv_timer_t * timer)
{
    struct scroll_bar_s * scroll_bar = (struct scroll_bar_s *)timer->user_data;
    // 将选中的子对象滚动到可视区域中心,使用动画效果
    lv_obj_scroll_to_view(scroll_bar->children[scroll_bar->selected],LV_ANIM_ON);
    // 定时器触发一次就暂停,避免持续执行
    lv_timer_pause(scroll_bar->timer);
}

/**
 * @brief 滚动条结束回调函数
 * @param e 事件对象指针
 * @note 功能说明:
 *       1. 当滚动结束时被调用
 *       2. 重置并恢复定时器,启动回正动画
 *       3. 确保选中项自动对齐到中心位置
 */
static void scroll_bar_scroll_end_cb(lv_event_t * e)
{
    struct scroll_bar_s * scroll_bar = lv_event_get_user_data(e);
    // 检查定时器是否存在
    if(scroll_bar->timer){
        // 重置定时器(重新计算到期时间)
        lv_timer_reset(scroll_bar->timer);
        // 恢复定时器执行,开始倒计时执行回正操作
        lv_timer_resume(scroll_bar->timer);
    }
}

/**
 * @brief 创建滚动栏组件(使用已有页面模式)
 * @param parent 父对象指针
 * @param scroll_bar 滚动条配置结构体指针
 * @param existing_pages 已有的页面对象数组
 * @param page_count 页面数量
 * @return 返回创建的内容对象指针,失败返回NULL
 * @note 功能说明:
 *       1. 创建可滚动的容器对象
 *       2. 使用传入的已有页面,而不是动态创建
 *       3. 对子对象进行排序和布局(选中项放在中间)
 *       4. 设置滚动吸附效果(CENTER对齐)
 *       5. 注册滚动和回正相关的回调函数
 *       6. 初始化回正定时器
 */
lv_obj_t * scroll_bar_create_from_existing(
    lv_obj_t * parent,
    struct scroll_bar_s *scroll_bar,
    lv_obj_t ** existing_pages,
    uint16_t page_count)
{
    int src_idx = 0;  // 源索引,用于重新排序子对象

    // 更新页面数量
    scroll_bar->child_nums = page_count;

    // 创建内容容器作为滚动区域
    scroll_bar->content = lv_obj_create(parent);
    // 移除所有默认样式
    lv_obj_remove_style_all(scroll_bar->content);
    // 设置容器大小为父容器的100%
    lv_obj_set_size(scroll_bar->content,LV_PCT(100),LV_PCT(100));
    // 设置水平滚动吸附效果为居中对齐(停止时滚动到子对象中心)
    lv_obj_set_scroll_snap_x(scroll_bar->content, LV_SCROLL_SNAP_CENTER);
    // 设置垂直滚动吸附效果为居中对齐
    lv_obj_set_scroll_snap_y(scroll_bar->content, LV_SCROLL_SNAP_CENTER);
    // 如果配置了单步滚动,则启用一次只滚动一个子对象的模式
    if(scroll_bar->onesnap == 1){
        lv_obj_add_flag(scroll_bar->content,LV_OBJ_FLAG_SCROLL_ONE);
    }

    // 为子对象指针数组分配内存(存储所有子对象的引用)
    scroll_bar->children = (lv_obj_t **)lv_mem_alloc(sizeof(lv_obj_t *)*scroll_bar->child_nums);
    if(scroll_bar->children == NULL){
        return NULL;  // 内存分配失败
    }

    // 创建回正定时器:600ms后触发,循环执行
    scroll_bar->timer = lv_timer_create(scroll_bar_timer_cb,600,scroll_bar);
    // 设置定时器重复次数为-1(无限次重复)
    lv_timer_set_repeat_count(scroll_bar->timer,-1);
    // 初始暂停定时器(等滚动结束才会启动)
    lv_timer_pause(scroll_bar->timer);

    // 检查初始选中索引是否越界
    if(scroll_bar->selected >= scroll_bar->child_nums){
        src_idx = scroll_bar->child_nums -1;  // 修正为最后一个子对象
    }else{
        src_idx = scroll_bar->selected;  // 使用配置的初始选中项
    }

    // 【关键步骤:使用已有页面而不是动态创建】
    for(uint16_t i=0;i <scroll_bar->child_nums;i++){
        // 使用传入的已有页面
        scroll_bar->children[i] = existing_pages[i];
        // 将页面的父对象设置为内容容器
        lv_obj_set_parent(existing_pages[i], scroll_bar->content);
        // 移除页面的可点击属性(只有选中项才有)
        lv_obj_clear_flag(existing_pages[i],LV_OBJ_FLAG_CLICKABLE);
        // 将页面中心对齐父容器中心
        lv_obj_center(existing_pages[i]);
        // 添加事件冒泡标志(子对象的事件可以传递到父对象)
        lv_obj_add_flag(existing_pages[i],LV_OBJ_FLAG_EVENT_BUBBLE);
        // 移除页面的滚动属性(只有父容器可以滚动)
        lv_obj_clear_flag(existing_pages[i], LV_OBJ_FLAG_SCROLLABLE);

        // 判断是否为选中项
        if(i==scroll_bar->selected){
            // 选中项使用原始大小
            lv_obj_set_size(existing_pages[i],scroll_bar->item_size.width,scroll_bar->item_size.height);
            // 如果有缩放回调,则调用(传入最大缩放比例)
            if(scroll_bar->item_childs_scale_cb){
                scroll_bar->item_childs_scale_cb(existing_pages[i],scroll_bar->scale_max);
            }
            // 设置选中项透明度
            if(scroll_bar->opacity_enable){
                lv_obj_set_style_opa(existing_pages[i], scroll_bar->opacity_selected, 0);
            }
        }else{
            // 非选中项缩小显示
            lv_obj_set_size(existing_pages[i],scroll_bar->item_size.width*scroll_bar->scale_min,scroll_bar->item_size.height*scroll_bar->scale_min);
            // 如果有缩放回调,则调用(传入最小缩放比例)
            if(scroll_bar->item_childs_scale_cb){
                scroll_bar->item_childs_scale_cb(existing_pages[i],scroll_bar->scale_min);
            }
            // 设置未选中项透明度
            if(scroll_bar->opacity_enable){
                lv_obj_set_style_opa(existing_pages[i], scroll_bar->opacity_unselected, 0);
            }
        }
    }


    // 【关键步骤1:重新排序子对象】
    // 将选中项移动到中间位置,实现"当前选中项居中显示"的效果
    if(scroll_bar->child_nums%2==0){  // 子对象数量为偶数
        for(int i=0;i <scroll_bar->child_nums;i++){
            if(src_idx >= scroll_bar->child_nums){
                src_idx = 0;  // 索引越界时回到开头(实现循环)
            }
            // 将前半部分子对象移到后半部分
            if(i < (scroll_bar->child_nums)/2){
                lv_obj_move_to_index(scroll_bar->children[src_idx],i + (scroll_bar->child_nums)/2);
            }else{
                // 后半部分子对象移到前半部分
                lv_obj_move_to_index(scroll_bar->children[src_idx],i - (scroll_bar->child_nums)/2);
            }
            src_idx ++;  // 移动到下一个源索引
        }
    }else{  // 子对象数量为奇数
        for(int i=0;i <scroll_bar->child_nums;i++){
            if(src_idx >= scroll_bar->child_nums){
                src_idx = 0;  // 索引越界时回到开头
            }
            if(i <= (scroll_bar->child_nums)/2){
                // 将前半部分子对象(包括中间)移到后半部分
                lv_obj_move_to_index(scroll_bar->children[src_idx],i + (scroll_bar->child_nums)/2);
            }else{
                // 后半部分子对象移到前半部分
                lv_obj_move_to_index(scroll_bar->children[src_idx],i - (scroll_bar->child_nums+1)/2);
            }
            src_idx ++;
        }
    }

    // 【关键步骤2:设置子对象位置】
    // 按照设定的间距依次排列子对象
    for(int i=0;i <scroll_bar->child_nums;i++){
        lv_obj_t * child = lv_obj_get_child(scroll_bar->content,i);
        if(scroll_bar->direction == 0){  // 水平滚动
            // 设置X坐标:子对象间距 * 索引
            lv_obj_set_x(child,scroll_bar->spacing*i);
        }else{  // 垂直滚动
            // 设置Y坐标:子对象间距 * 索引
            lv_obj_set_y(child,scroll_bar->spacing*i);
        }
    }
    // 滚动到选中项位置(无动画,直接跳转)
    lv_obj_scroll_to_view(scroll_bar->children[scroll_bar->selected],LV_ANIM_OFF);
    // 为选中项添加可点击属性(只有选中项可以被点击)
    lv_obj_add_flag(scroll_bar->children[scroll_bar->selected],LV_OBJ_FLAG_CLICKABLE);
    // 为内容容器注册滚动事件回调(实时处理滚动过程中的效果)
    lv_obj_add_event_cb(scroll_bar->content,scroll_bar_scroll_cb,LV_EVENT_SCROLL,scroll_bar);
    // 为内容容器注册滚动结束事件回调(触发回正)
    lv_obj_add_event_cb(scroll_bar->content,scroll_bar_scroll_end_cb,LV_EVENT_SCROLL_END,scroll_bar);
    // 为内容容器注册删除事件回调(清理资源)
    lv_obj_add_event_cb(scroll_bar->content,scroll_bar_destory_cb,LV_EVENT_DELETE,scroll_bar);
    return scroll_bar->content;
}

/**
 * @brief 创建滚动条组件(动态创建模式,需要提供创建回调)
 * @param parent 父对象指针
 * @param scroll_bar 滚动条配置结构体指针
 * @return 返回创建的内容对象指针,失败返回NULL
 */
lv_obj_t * scroll_bar_create(lv_obj_t * parent, struct scroll_bar_s *scroll_bar)
{
    int src_idx = 0;  // 源索引,用于重新排序子对象
    // 创建内容容器作为滚动区域
    scroll_bar->content = lv_obj_create(parent);
    // 移除所有默认样式
    lv_obj_remove_style_all(scroll_bar->content);
    // 设置容器大小为父容器的100%
    lv_obj_set_size(scroll_bar->content,LV_PCT(100),LV_PCT(100));
    // 设置水平滚动吸附效果为居中对齐(停止时滚动到子对象中心)
    lv_obj_set_scroll_snap_x(scroll_bar->content, LV_SCROLL_SNAP_CENTER);
    // 设置垂直滚动吸附效果为居中对齐
    lv_obj_set_scroll_snap_y(scroll_bar->content, LV_SCROLL_SNAP_CENTER);
    // 如果配置了单步滚动,则启用一次只滚动一个子对象的模式
    if(scroll_bar->onesnap == 1){
        lv_obj_add_flag(scroll_bar->content,LV_OBJ_FLAG_SCROLL_ONE);
    }
    // 为子对象指针数组分配内存(存储所有子对象的引用)
    scroll_bar->children = (lv_obj_t **)lv_mem_alloc(sizeof(lv_obj_t *)*scroll_bar->child_nums);
    if(scroll_bar->children == NULL){
        return NULL;  // 内存分配失败
    }

    // 创建回正定时器:600ms后触发,循环执行
    scroll_bar->timer = lv_timer_create(scroll_bar_timer_cb,600,scroll_bar);
    // 设置定时器重复次数为-1(无限次重复)
    lv_timer_set_repeat_count(scroll_bar->timer,-1);
    // 初始暂停定时器(等滚动结束才会启动)
    lv_timer_pause(scroll_bar->timer);

    // 检查初始选中索引是否越界
    if(scroll_bar->selected >= scroll_bar->child_nums){
        src_idx = scroll_bar->child_nums -1;  // 修正为最后一个子对象
    }else{
        src_idx = scroll_bar->selected;  // 使用配置的初始选中项
    }

    // 创建所有子对象
    for(uint16_t i=0;i <scroll_bar->child_nums;i++){
        // 在内容容器中创建子对象
        scroll_bar->children[i] = lv_obj_create(scroll_bar->content);
        // 调用回调函数创建子对象的内容(如图片、文字等)
        scroll_bar->item_childs_create_cb(scroll_bar->children[i],i);
        // 移除子对象的可点击属性(只有选中项才有)
        lv_obj_clear_flag(scroll_bar->children[i],LV_OBJ_FLAG_CLICKABLE);
        // 将子对象中心对其父容器中心
        lv_obj_center(scroll_bar->children[i]);
        // 添加事件冒泡标志(子对象的事件可以传递到父对象)
        lv_obj_add_flag(scroll_bar->children[i],LV_OBJ_FLAG_EVENT_BUBBLE);
        // 移除子对象的滚动属性(只有父容器可以滚动)
        lv_obj_clear_flag(scroll_bar->children[i], LV_OBJ_FLAG_SCROLLABLE);
        // 判断是否为选中项
        if(i==scroll_bar->selected){
            // 选中项使用原始大小
            lv_obj_set_size(scroll_bar->children[i],scroll_bar->item_size.width,scroll_bar->item_size.height);
            // 如果有缩放回调,则调用(传入最大缩放比例)
            if(scroll_bar->item_childs_scale_cb){
                scroll_bar->item_childs_scale_cb(scroll_bar->children[i],scroll_bar->scale_max);
            }
            // 设置选中项透明度
            if(scroll_bar->opacity_enable){
                lv_obj_set_style_opa(scroll_bar->children[i], scroll_bar->opacity_selected, 0);
            }
        }else{
            // 非选中项缩小显示
            lv_obj_set_size(scroll_bar->children[i],scroll_bar->item_size.width*scroll_bar->scale_min,scroll_bar->item_size.height*scroll_bar->scale_min);
            // 如果有缩放回调,则调用(传入最小缩放比例)
            if(scroll_bar->item_childs_scale_cb){
                scroll_bar->item_childs_scale_cb(scroll_bar->children[i],scroll_bar->scale_min);
            }
            // 设置未选中项透明度
            if(scroll_bar->opacity_enable){
                lv_obj_set_style_opa(scroll_bar->children[i], scroll_bar->opacity_unselected, 0);
            }
        }
    }


    // 【关键步骤1:重新排序子对象】
    // 将选中项移动到中间位置,实现"当前选中项居中显示"的效果
    if(scroll_bar->child_nums%2==0){  // 子对象数量为偶数
        for(int i=0;i <scroll_bar->child_nums;i++){
            if(src_idx >= scroll_bar->child_nums){
                src_idx = 0;  // 索引越界时回到开头(实现循环)
            }
            // 将前半部分子对象移到后半部分
            if(i < (scroll_bar->child_nums)/2){
                lv_obj_move_to_index(scroll_bar->children[src_idx],i + (scroll_bar->child_nums)/2);
            }else{
                // 后半部分子对象移到前半部分
                lv_obj_move_to_index(scroll_bar->children[src_idx],i - (scroll_bar->child_nums)/2);
            }
            src_idx ++;  // 移动到下一个源索引
        }
    }else{  // 子对象数量为奇数
        for(int i=0;i <scroll_bar->child_nums;i++){
            if(src_idx >= scroll_bar->child_nums){
                src_idx = 0;  // 索引越界时回到开头
            }
            if(i <= (scroll_bar->child_nums)/2){
                // 将前半部分子对象(包括中间)移到后半部分
                lv_obj_move_to_index(scroll_bar->children[src_idx],i + (scroll_bar->child_nums)/2);
            }else{
                // 后半部分子对象移到前半部分
                lv_obj_move_to_index(scroll_bar->children[src_idx],i - (scroll_bar->child_nums+1)/2);
            }
            src_idx ++;
        }
    }

    // 【关键步骤2:设置子对象位置】
    // 按照设定的间距依次排列子对象
    for(int i=0;i <scroll_bar->child_nums;i++){
        lv_obj_t * child = lv_obj_get_child(scroll_bar->content,i);
        if(scroll_bar->direction == 0){  // 水平滚动
            // 设置X坐标:子对象间距 * 索引
            lv_obj_set_x(child,scroll_bar->spacing*i);
        }else{  // 垂直滚动
            // 设置Y坐标:子对象间距 * 索引
            lv_obj_set_y(child,scroll_bar->spacing*i);
        }
    }
    // 滚动到选中项位置(无动画,直接跳转)
    lv_obj_scroll_to_view(scroll_bar->children[scroll_bar->selected],LV_ANIM_OFF);
    // 为选中项添加可点击属性(只有选中项可以被点击)
    lv_obj_add_flag(scroll_bar->children[scroll_bar->selected],LV_OBJ_FLAG_CLICKABLE);
    // 为内容容器注册滚动事件回调(实时处理滚动过程中的效果)
    lv_obj_add_event_cb(scroll_bar->content,scroll_bar_scroll_cb,LV_EVENT_SCROLL,scroll_bar);
    // 为内容容器注册滚动结束事件回调(触发回正)
    lv_obj_add_event_cb(scroll_bar->content,scroll_bar_scroll_end_cb,LV_EVENT_SCROLL_END,scroll_bar);
    // 为内容容器注册删除事件回调(清理资源)
    lv_obj_add_event_cb(scroll_bar->content,scroll_bar_destory_cb,LV_EVENT_DELETE,scroll_bar);
    return scroll_bar->content;
}


void scroll_bar_refresh(struct scroll_bar_s * scroll_bar)
{
    int src_idx = 0;
    if(scroll_bar->onesnap){
        lv_obj_add_flag(scroll_bar->content,LV_OBJ_FLAG_SCROLL_ONE);
    }else{
        lv_obj_clear_flag(scroll_bar->content,LV_OBJ_FLAG_SCROLL_ONE);
    }

    if(scroll_bar->selected >= scroll_bar->child_nums){
        src_idx = scroll_bar->child_nums -1;
    }else{
        src_idx = scroll_bar->selected;
    }

    for(uint16_t i=0;i <scroll_bar->child_nums;i++){
        lv_obj_clear_flag(scroll_bar->children[i],LV_OBJ_FLAG_CLICKABLE);
        lv_obj_center(scroll_bar->children[i]);
        lv_obj_add_flag(scroll_bar->children[i],LV_OBJ_FLAG_EVENT_BUBBLE);
        lv_obj_clear_flag(scroll_bar->children[i], LV_OBJ_FLAG_SCROLLABLE);
        if(i==scroll_bar->selected){
            lv_obj_set_size(scroll_bar->children[i],scroll_bar->item_size.width,scroll_bar->item_size.height);
            if(scroll_bar->item_childs_scale_cb){
                scroll_bar->item_childs_scale_cb(scroll_bar->children[i],scroll_bar->scale_max);
            }
            // 设置选中项透明度
            if(scroll_bar->opacity_enable){
                lv_obj_set_style_opa(scroll_bar->children[i], scroll_bar->opacity_selected, 0);
            }
        }else{
            lv_obj_set_size(scroll_bar->children[i],scroll_bar->item_size.width*scroll_bar->scale_min,scroll_bar->item_size.height*scroll_bar->scale_min);
            if(scroll_bar->item_childs_scale_cb){
                scroll_bar->item_childs_scale_cb(scroll_bar->children[i],scroll_bar->scale_min);
            }
            // 设置未选中项透明度
            if(scroll_bar->opacity_enable){
                lv_obj_set_style_opa(scroll_bar->children[i], scroll_bar->opacity_unselected, 0);
            }
        }
    }

    if(scroll_bar->child_nums%2==0){
        for(int i=0;i <scroll_bar->child_nums;i++){
            if(src_idx >= scroll_bar->child_nums){
                src_idx = 0;
            }
            if(i < (scroll_bar->child_nums)/2){
                lv_obj_move_to_index(scroll_bar->children[src_idx],i + (scroll_bar->child_nums)/2);
            }else{
                lv_obj_move_to_index(scroll_bar->children[src_idx],i - (scroll_bar->child_nums)/2);
            }
            src_idx ++;
        }
    }else{
        for(int i=0;i <scroll_bar->child_nums;i++){
            if(src_idx >= scroll_bar->child_nums){
                src_idx = 0;
            }
            if(i <= (scroll_bar->child_nums)/2){
                lv_obj_move_to_index(scroll_bar->children[src_idx],i + (scroll_bar->child_nums)/2);
            }else{
                lv_obj_move_to_index(scroll_bar->children[src_idx],i - (scroll_bar->child_nums+1)/2);
            }
            src_idx ++;
        }
    }

    for(int i=0;i <scroll_bar->child_nums;i++){
        lv_obj_t * child = lv_obj_get_child(scroll_bar->content,i);
        if(scroll_bar->direction){
            lv_obj_set_y(child,scroll_bar->spacing*i);
        }else{
            lv_obj_set_x(child,scroll_bar->spacing*i);
        }
    }
    //滚动到选中项
    lv_obj_scroll_to_view(scroll_bar->children[scroll_bar->selected],LV_ANIM_OFF);
    //为选中项添加可点击属性
    lv_obj_add_flag(scroll_bar->children[scroll_bar->selected],LV_OBJ_FLAG_CLICKABLE);
}


/**
 * @brief 滚动事件回调函数(核心逻辑)
 * @param e 事件对象指针
 * @note 功能说明:
 *       1. 【核心功能】实现无限循环滚动:当滚动到边界时,通过交换子对象位置来模拟无限循环
 *       2. 【视觉效果】根据子对象距离中心的距离计算缩放比例,实现3D滚轮效果
 *       3. 【交互优化】更新选中状态,只允许中心子对象被点击
 *       4. 【性能优化】可选隐藏远离中心的子对象
 */
static void scroll_bar_scroll_cb(lv_event_t * e)
{
    float item_scale = 1.0;  // 子对象缩放比例
    lv_obj_t * list = lv_event_get_target(e);  // 获取触发事件的对象(内容容器)
    lv_area_t child_a;  // 子对象的区域信息
    volatile int32_t diff_x;  // 子对象中心与容器中心的X轴距离
    volatile int32_t diff_y;  // 子对象中心与容器中心的Y轴距离
    int32_t child_x_center;  // 子对象的X轴中心坐标
    int32_t child_y_center;  // 子对象的Y轴中心坐标
    lv_area_t cont_a;  // 容器的区域信息
    struct scroll_bar_s * scroll_bar = lv_event_get_user_data(e);  // 获取用户数据(滚动条配置)
    int count = lv_obj_get_child_cnt(scroll_bar->content);  // 获取子对象数量
    lv_obj_get_coords(scroll_bar->content, &cont_a);  // 获取容器的坐标区域
    int32_t cont_x_center = cont_a.x1 + lv_area_get_width(&cont_a) / 2;  // 计算容器X轴中心
    int32_t cont_y_center = cont_a.y1 + lv_area_get_height(&cont_a) / 2;  // 计算容器Y轴中心
    // 获取当前滚动位置(根据方向选择X或Y轴)
    lv_coord_t scrl_pos = scroll_bar->direction == 0 ? lv_obj_get_scroll_x(scroll_bar->content) : lv_obj_get_scroll_y(scroll_bar->content);

    // 【功能:暂停回正定时器】
    // 如果用户正在滚动,暂停回正定时器,避免自动回正干扰用户操作
    if(scroll_bar->timer){      //如果定时器正在运行就暂停
        if(scroll_bar->timer->paused == false){
            lv_timer_pause(scroll_bar->timer);
        }
    }

    // 【核心功能:无限循环 - 向右滚动超过边界】
    // 当滚动位置超过右边界(容器中心 + 半数子对象 * 间距 + 0.5个间距)时
    if(scrl_pos > scroll_bar->spacing * scroll_bar->child_nums / 2 + scroll_bar->spacing / 2){
        // 步骤1:相邻子对象交换位置(从左到右依次交换,实现循环移位)
        for(int i=0;i<count-1;i++){
            lv_obj_t * item = lv_obj_get_child(list,i);
            lv_obj_t * item1 = lv_obj_get_child(list,i+1);
            lv_obj_swap(item,item1);  // 交换第i个和第i+1个子对象
        }
        // 步骤2:重新设置所有子对象的物理位置
        for(int i=0;i <scroll_bar->child_nums;i++){
            lv_obj_t * child = lv_obj_get_child(scroll_bar->content,i);
            if(scroll_bar->direction == 0){  // 水平滚动
                lv_obj_set_x(child,scroll_bar->spacing*i);
            }else{  // 垂直滚动
                lv_obj_set_y(child,scroll_bar->spacing*i);
            }
        }
        // 步骤3:调整滚动位置,使视觉效果平滑(减去一个间距)
        if(scroll_bar->direction == 0){
            lv_obj_scroll_to_x(list, scrl_pos-scroll_bar->spacing, LV_ANIM_OFF);
        }else{
            lv_obj_scroll_to_y(list, scrl_pos-scroll_bar->spacing, LV_ANIM_OFF);
        }
    }
    // 【核心功能:无限循环 - 向左滚动超过边界】
    // 当滚动位置小于左边界(容器中心 - 半数子对象 * 间距 - 0.5个间距)时
    else if(scrl_pos < scroll_bar->spacing * scroll_bar->child_nums / 2 - scroll_bar->spacing / 2){
        // 步骤1:相邻子对象交换位置(从右到左依次交换,实现反向循环移位)
        for(int i=count-2;i>=0;i--){
            lv_obj_t * item = lv_obj_get_child(list,i);
            lv_obj_t * item1 = lv_obj_get_child(list,i+1);
            lv_obj_swap(item,item1);  // 交换第i个和第i+1个子对象
        }
        // 步骤2:重新设置所有子对象的物理位置
        for(int i=0;i <scroll_bar->child_nums;i++){
            lv_obj_t * child = lv_obj_get_child(scroll_bar->content,i);
            if(scroll_bar->direction == 0){
                lv_obj_set_x(child,scroll_bar->spacing*i);
            }else{
                lv_obj_set_y(child,scroll_bar->spacing*i);
            }
        }
        // 步骤3:调整滚动位置,使视觉效果平滑(加上一个间距)
        if(scroll_bar->direction == 0){
            lv_obj_scroll_to_x(list, scrl_pos+scroll_bar->spacing, LV_ANIM_OFF);
        }else{
            lv_obj_scroll_to_y(list, scrl_pos+scroll_bar->spacing, LV_ANIM_OFF);
        }
    }
    // 【视觉效果:计算并应用每个子对象的缩放比例和选中状态】
    for(int i=0;i <scroll_bar->child_nums;i++){
        lv_obj_t * child = lv_obj_get_child(scroll_bar->content,i);  // 获取子对象
        lv_obj_get_coords(child, &child_a);  // 获取子对象的位置区域

        if(scroll_bar->direction == 0){  // 水平滚动方向
            // 计算子对象的X轴中心坐标
            child_x_center = child_a.x1 + lv_area_get_width(&child_a) / 2;
            // 计算子对象中心与容器中心的距离(绝对值)
            diff_x = child_x_center - cont_x_center;
            diff_x = LV_ABS(diff_x);
            // 【核心算法:根据距离计算缩放比例】
            // 如果距离大于等于一个间距,则使用最小缩放比例
            if(diff_x>=scroll_bar->spacing){
                item_scale = scroll_bar->scale_min;
            }else{
                // 否则使用线性插值计算缩放比例(距离越近,缩放越大)
                // 公式:scale_min + (scale_max - scale_min) * (间距 - 距离) / 间距
                item_scale = scroll_bar->scale_min + (scroll_bar->scale_max-scroll_bar->scale_min) * (scroll_bar->spacing - diff_x)/scroll_bar->spacing;
            }
            // 【交互功能:更新选中状态】
            // 如果子对象距离中心小于半个间距,则认为该子对象被选中
            if(diff_x < scroll_bar->spacing/2){
                // 查找并更新选中的子对象索引
                for(uint16_t j=0;j<scroll_bar->child_nums;j++){
                    if(scroll_bar->children[j]==child){
                        scroll_bar->selected = j;
                        break;
                    }
                }
                // 为选中的子对象添加可点击属性
                lv_obj_add_flag(child,LV_OBJ_FLAG_CLICKABLE);
                // 设置选中项透明度
                if(scroll_bar->opacity_enable){
                    lv_obj_set_style_opa(child, scroll_bar->opacity_selected, 0);
                }
                // 如果启用了优化模式,确保子对象可见
                if(scroll_bar->optimized){
                    lv_obj_clear_flag(child,LV_OBJ_FLAG_HIDDEN);
                }
            }else{
                // 非选中的子对象移除可点击属性
                lv_obj_clear_flag(child,LV_OBJ_FLAG_CLICKABLE);
                // 设置未选中项透明度
                if(scroll_bar->opacity_enable){
                    lv_obj_set_style_opa(child, scroll_bar->opacity_unselected, 0);
                }
                // 如果启用了优化模式,根据距离决定是否隐藏子对象(提升性能)
                if(scroll_bar->optimized){
                    if(diff_x < lv_obj_get_width(scroll_bar->content)/2 + scroll_bar->spacing/2){
                        lv_obj_clear_flag(child,LV_OBJ_FLAG_HIDDEN);
                    }else{
                        lv_obj_add_flag(child,LV_OBJ_FLAG_HIDDEN);
                    }
                }
            }
        }else{  // 垂直滚动方向
            // 计算子对象的Y轴中心坐标
            child_y_center = child_a.y1 + lv_area_get_height(&child_a) / 2;
            // 计算子对象中心与容器中心的距离(绝对值)
            diff_y = child_y_center - cont_y_center;
            diff_y = LV_ABS(diff_y);
            // 【核心算法:根据距离计算缩放比例】
            if(diff_y>=scroll_bar->spacing){
                item_scale = scroll_bar->scale_min;
            }else{
                item_scale = scroll_bar->scale_min + (scroll_bar->scale_max-scroll_bar->scale_min) * (scroll_bar->spacing - diff_y)/scroll_bar->spacing;
            }
            // 【交互功能:更新选中状态】
            if(diff_y < scroll_bar->spacing/2){
                for(uint16_t j=0;j<scroll_bar->child_nums;j++){
                    if(scroll_bar->children[j]==child){
                        scroll_bar->selected = j;
                        break;
                    }
                }
                lv_obj_add_flag(child,LV_OBJ_FLAG_CLICKABLE);
                // 设置选中项透明度
                if(scroll_bar->opacity_enable){
                    lv_obj_set_style_opa(child, scroll_bar->opacity_selected, 0);
                }
                if(scroll_bar->optimized){
                    lv_obj_clear_flag(child,LV_OBJ_FLAG_HIDDEN);
                }
            }else{
                lv_obj_clear_flag(child,LV_OBJ_FLAG_CLICKABLE);
                // 设置未选中项透明度
                if(scroll_bar->opacity_enable){
                    lv_obj_set_style_opa(child, scroll_bar->opacity_unselected, 0);
                }
                if(scroll_bar->optimized){
                    if(diff_y < lv_obj_get_height(scroll_bar->content)){
                        lv_obj_clear_flag(child,LV_OBJ_FLAG_HIDDEN);
                    }else{
                        lv_obj_add_flag(child,LV_OBJ_FLAG_HIDDEN);
                    }
                }
            }
        }

        // 【视觉效果:应用计算出的缩放比例】
        lv_obj_set_size(child,scroll_bar->item_size.width*item_scale,scroll_bar->item_size.height*item_scale);
        // 如果有缩放回调函数,则调用(用于子对象内部元素的缩放)
        if(scroll_bar->item_childs_scale_cb){
            scroll_bar->item_childs_scale_cb(child,item_scale);
        }
    }
}


/**
 * @brief 滚动条销毁回调函数
 * @param e 事件对象指针
 * @note 功能说明:
 *       1. 释放子对象指针数组内存
 *       2. 删除并清空回正定时器
 *       3. 防止内存泄漏
 */
static void scroll_bar_destory_cb(lv_event_t * e)
{
    struct scroll_bar_s * scroll_bar = (struct scroll_bar_s *)lv_event_get_user_data(e);
    // 释放子对象指针数组的内存
    if(scroll_bar->children){
        lv_mem_free(scroll_bar->children);
        scroll_bar->children = NULL;
    }
    // 删除回正定时器
        if(scroll_bar->timer){
            lv_timer_del(scroll_bar->timer);
            scroll_bar->timer = NULL;
        }
}
