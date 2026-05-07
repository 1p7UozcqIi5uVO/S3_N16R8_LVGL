/**
 * @file lv_hal_disp.h
 *
 * @description 显示驱动 HAL 接口头文件
 *
 */

#ifndef LV_HAL_DISP_H
#define LV_HAL_DISP_H

#ifdef __cplusplus
extern "C"
{
#endif

/*********************
 *      INCLUDES
 *********************/
#include <stdint.h>
#include <stdbool.h>
#include "lv_hal.h"
#include "../draw/lv_draw.h"
#include "../misc/lv_color.h"
#include "../misc/lv_area.h"
#include "../misc/lv_ll.h"
#include "../misc/lv_timer.h"
#include "../misc/lv_ll.h"

/*********************
 *      DEFINES
 *********************/
#ifndef LV_INV_BUF_SIZE
#define LV_INV_BUF_SIZE 32 /*无效区域的缓冲区大小*/
#endif

#ifndef LV_ATTRIBUTE_FLUSH_READY
#define LV_ATTRIBUTE_FLUSH_READY
#endif

    /**********************
     *      TYPEDEFS
     **********************/

    struct _lv_obj_t;
    struct _lv_disp_t;
    struct _lv_disp_drv_t;
    struct _lv_theme_t;

    /**
     * Structure for holding display buffer information.
     * 用于保存显示缓冲区信息的结构体。
     */
    typedef struct _lv_disp_draw_buf_t
    {
        void *buf1; /**< 第一个显示缓冲区。*/
        void *buf2; /**< 第二个显示缓冲区。*/

        /*Internal, used by the library*/
        void *buf_act;
        uint32_t size; /*以像素为单位的大小*/
        /*1: 正在刷新。（不能是位域，因为当从中断中清除时可能出现读-修改-写问题）*/
        volatile int flushing;
        /*1: 这是最后一个要刷新的块。（不能是位域，因为当从中断中清除时可能出现读-修改-写问题）*/
        volatile int flushing_last;
        volatile uint32_t last_area : 1; /*1: 最后一个区域正在渲染*/
        volatile uint32_t last_part : 1; /*1: 当前区域的最后一部分正在渲染*/
    } lv_disp_draw_buf_t;

    typedef enum
    {
        LV_DISP_ROT_NONE = 0,
        LV_DISP_ROT_90,
        LV_DISP_ROT_180,
        LV_DISP_ROT_270
    } lv_disp_rot_t;

    /**
     * Display Driver structure to be registered by HAL.
     * 由HAL注册的显示驱动结构体。
     * Only its pointer will be saved in `lv_disp_t` so it should be declared as
     * 只保存其指针到 `lv_disp_t`，因此应该声明为 `static lv_disp_drv_t my_drv` 或动态分配。
     */
    typedef struct _lv_disp_drv_t
    {

        lv_coord_t hor_res; /**< 水平分辨率。*/
        lv_coord_t ver_res; /**< 垂直分辨率。*/

        lv_coord_t
            physical_hor_res; /**< 完整/物理显示器的水平分辨率。全屏模式设置为 -1。*/
        lv_coord_t
            physical_ver_res; /**< 完整/物理显示器的垂直分辨率。全屏模式设置为 -1。*/
        lv_coord_t
            offset_x;        /**< 从完整/物理显示器的水平偏移。全屏模式设置为 0。*/
        lv_coord_t offset_y; /**< 从完整/物理显示器的垂直偏移。全屏模式设置为 0。*/

        /** Pointer to a buffer initialized with `lv_disp_draw_buf_init()`.
         * 指向使用 `lv_disp_draw_buf_init()` 初始化的缓冲区的指针。
         * LVGL 将使用此缓冲区绘制屏幕内容
         * LVGL will use this buffer(s) to draw the screens contents*/

        lv_disp_draw_buf_t *draw_buf;

        uint32_t direct_mode : 1;   /**< 1: 使用屏幕大小的缓冲区并绘制到绝对坐标*/
        uint32_t full_refresh : 1;  /**< 1: 始终重绘整个屏幕*/
        uint32_t sw_rotate : 1;     /**< 1: 使用软件旋转（较慢）*/
        uint32_t antialiasing : 1;  /**< 1: 在此显示器上启用抗锯齿。*/
        uint32_t rotated : 2;       /**< 1: 将显示器旋转 90 度。@warning 不会为你更新坐标！*/
        uint32_t screen_transp : 1; /**如果屏幕没有实心（opa == LV_OPA_COVER）背景，则处理它。
                                     * 仅在需要时使用，因为速度较慢。*/

        uint32_t dpi : 10; /** 显示器的 DPI（每英寸点数）。默认值为 `LV_DPI_DEF`。*/

        /** MANDATORY: Write the internal buffer (draw_buf) to the display. 'lv_disp_flush_ready()' has to be
         * 必需：将内部缓冲区（draw_buf）写入显示器。完成后必须调用 'lv_disp_flush_ready()'*/
        void (*flush_cb)(struct _lv_disp_drv_t *disp_drv, const lv_area_t *area, lv_color_t *color_p);

        /** OPTIONAL: Extend the invalidated areas to match with the display drivers requirements
         * 可选：扩展无效区域以匹配显示驱动器的要求
         * 例如在单色显示器上将 `y` 舍入到 8、16 等
         * E.g. round `y` to, 8, 16 ..) on a monochrome display*/

        void (*rounder_cb)(struct _lv_disp_drv_t *disp_drv, lv_area_t *area);

        /** OPTIONAL: Set a pixel in a buffer according to the special requirements of the display
         * 可选：根据显示器的特殊要求设置缓冲区中的像素
         * Can be used for color format not supported in LittelvGL. E.g. 2 bit -> 4 gray scales
         * 可用于 LVGL 不支持的颜色格式。例如：2 位 -> 4 级灰度
         * @note 比使用支持的颜色格式绘制慢得多。
         */

        void (*set_px_cb)(struct _lv_disp_drv_t *disp_drv, uint8_t *buf, lv_coord_t buf_w, lv_coord_t x, lv_coord_t y,
                          lv_color_t color, lv_opa_t opa);

        void (*clear_cb)(struct _lv_disp_drv_t *disp_drv, uint8_t *buf, uint32_t size);

        /** OPTIONAL: Called after every refresh cycle to tell the rendering and flushing time + the
         * 可选：每次刷新周期后调用，以告知渲染和刷新时间 + 刷新的像素数量*/
        void (*monitor_cb)(struct _lv_disp_drv_t *disp_drv, uint32_t time, uint32_t px);

        /** OPTIONAL: Called periodically while lvgl waits for operation to be completed.
         * 可选：在 lvgl 等待操作完成时周期性调用。
         * For example flushing or GPU
         * 例如刷新或 GPU
         * 用户可以在这里执行非常简单的任务或让出任务
         * User can execute very simple tasks here or yield the task*/

        void (*wait_cb)(struct _lv_disp_drv_t *disp_drv);

        /** OPTIONAL: Called when lvgl needs any CPU cache that affects rendering to be cleaned
         * 可选：当 lvgl 需要清理影响渲染的 CPU 缓存时调用*/
        void (*clean_dcache_cb)(struct _lv_disp_drv_t *disp_drv);

        /** OPTIONAL: called when driver parameters are updated
         * 可选：当驱动参数更新时调用 */
        void (*drv_update_cb)(struct _lv_disp_drv_t *disp_drv);

        /** OPTIONAL: called when start rendering
         * 可选：开始渲染时调用 */
        void (*render_start_cb)(struct _lv_disp_drv_t *disp_drv);

        /** On CHROMA_KEYED images this color will be transparent.
         * 在色键图像上，此颜色将是透明的。
         * 默认为 `LV_COLOR_CHROMA_KEY`。(lv_conf.h)
         * `LV_COLOR_CHROMA_KEY` by default. (lv_conf.h)*/

        lv_color_t color_chroma_key;

        lv_draw_ctx_t *draw_ctx;
        void (*draw_ctx_init)(struct _lv_disp_drv_t *disp_drv, lv_draw_ctx_t *draw_ctx);
        void (*draw_ctx_deinit)(struct _lv_disp_drv_t *disp_drv, lv_draw_ctx_t *draw_ctx);
        size_t draw_ctx_size;

#if LV_USE_USER_DATA
        void *user_data; /**< 自定义显示驱动用户数据*/
#endif

    } lv_disp_drv_t;

    /**
     * Display structure.
     * 显示器结构体。
     * @note `lv_disp_drv_t` should be the first member of the structure.
     * @note `lv_disp_drv_t` 应该是结构的第一个成员。
     */
    typedef struct _lv_disp_t
    {
        /**< Driver to the display*/
        /**< 显示驱动程序*/
        struct _lv_disp_drv_t *driver;

        /**< A timer which periodically checks the dirty areas and refreshes them*/
        /**< 一个定期检查脏区域并刷新它们的定时器*/
        lv_timer_t *refr_timer;

        /**< The theme assigned to the screen*/
        /**< 分配给屏幕的主题*/
        struct _lv_theme_t *theme;

        /** Screens of the display*/
        /** 显示器的屏幕*/
        struct _lv_obj_t **screens;    /**< 屏幕对象数组。*/
        struct _lv_obj_t *act_scr;     /**< 此显示器上当前活动的屏幕*/
        struct _lv_obj_t *prev_scr;    /**< 上一个屏幕。用于屏幕动画*/
        struct _lv_obj_t *scr_to_load; /**< 准备在 lv_scr_load_anim 中加载的屏幕*/
        struct _lv_obj_t *top_layer;   /**< @see lv_disp_get_layer_top*/
        struct _lv_obj_t *sys_layer;   /**< @see lv_disp_get_layer_sys*/
        uint32_t screen_cnt;
        uint8_t draw_prev_over_act : 1;    /**< 1: 在活动屏幕上绘制上一个屏幕*/
        uint8_t del_prev : 1;              /**< 1: 当屏幕加载动画完成时自动删除上一个屏幕*/
        uint8_t rendering_in_progress : 1; /**< 1: 当前屏幕渲染正在进行中*/

        lv_opa_t bg_opa;     /**<背景颜色或壁纸的不透明度*/
        lv_color_t bg_color; /**< 当屏幕透明时的默认显示颜色*/
        const void *bg_img;  /**< 作为壁纸显示的图像源*/

        /** Invalidated (marked to redraw) areas*/
        /**< 无效（标记为重绘）区域*/
        lv_area_t inv_areas[LV_INV_BUF_SIZE];
        uint8_t inv_area_joined[LV_INV_BUF_SIZE];
        uint16_t inv_p;
        int32_t inv_en_cnt;

        /** Double buffer sync areas */
        /**< 双缓冲同步区域*/
        lv_ll_t sync_areas;

        /*Miscellaneous data*/
        /*杂项数据*/
        uint32_t last_activity_time; /**< 上次在此显示器上有活动的时间*/
    } lv_disp_t;

    /**********************
     * GLOBAL PROTOTYPES
     **********************/

    /**
     * 使用默认值初始化显示驱动程序。
     * 这用于在字段中设置已知值，而非内存中的无用数据。
     * 初始化之后，您可以安全地只设置所需的字段。
     * @param driver 指向要初始化的驱动程序变量的指针
     */
    void lv_disp_drv_init(lv_disp_drv_t *driver);

    /**
     * 初始化显示缓冲区
     * @param draw_buf 要初始化的`lv_disp_draw_buf_t`变量指针
     * @param buf1 LVGL用于绘制图像的缓冲区。
     *             必须指定，且不能为NULL。
     *             可以是用户分配的数组，例如`static lv_color_t disp_buf1[1024 * 10]`
     *             也可以是内存地址，例如在外部SRAM中
     * @param buf2 可选地指定第二个缓冲区，使图像渲染和图像刷新
     *             （发送到显示器）能够并行进行。
     *             在`disp_drv->flush`中，应使用DMA或类似硬件在后台将
     *             图像发送到显示器。
     *             这使得LVGL可以在发送前一帧的同时，将下一帧渲染到另一个缓冲区中。如果不使用，设置为`NULL`。
     * @param size_in_px_cnt `buf1`和`buf2`的大小（以像素数计）。
     */
    void lv_disp_draw_buf_init(lv_disp_draw_buf_t *draw_buf, void *buf1, void *buf2, uint32_t size_in_px_cnt);

    /**
     * 注册一个已初始化的显示驱动程序。
     * 自动将第一个显示器设置为活动状态。
     * @param driver 指向已初始化的 'lv_disp_drv_t' 变量的指针。仅保存其指针！
     * @return 指向新显示器的指针，若出错则返回 NULL
     */
    lv_disp_t *lv_disp_drv_register(lv_disp_drv_t *driver);

    /**
     * 在运行时更新驱动程序。
     * @param disp 指向显示器的指针。（`lv_disp_drv_register` 的返回值）
     * @param new_drv 指向新驱动程序的指针
     */
    void lv_disp_drv_update(lv_disp_t *disp, lv_disp_drv_t *new_drv);

    /**
     * 移除一个显示器
     * @param disp 指向显示器的指针
     */
    void lv_disp_remove(lv_disp_t *disp);

    /**
     * 设置默认显示器。新屏幕将默认在其上创建。
     * @param disp 指向显示器的指针
     */
    void lv_disp_set_default(lv_disp_t *disp);

    /**
     * 获取默认显示器
     * @return 指向默认显示器的指针
     */
    lv_disp_t *lv_disp_get_default(void);

    /**
     * 获取显示器的水平分辨率
     * @param disp 指向显示器的指针（为NULL时使用默认显示器）
     * @return 显示器的水平分辨率
     */
    lv_coord_t lv_disp_get_hor_res(lv_disp_t *disp);

    /**
     * 获取显示器的垂直分辨率
     * @param disp 指向显示器的指针（为NULL时使用默认显示器）
     * @return 显示器的垂直分辨率
     */
    lv_coord_t lv_disp_get_ver_res(lv_disp_t *disp);

    /**
     * 获取显示器的完整/物理水平分辨率
     * @param disp 指向显示器的指针（为NULL时使用默认显示器）
     * @return 显示器的完整/物理水平分辨率
     */
    lv_coord_t lv_disp_get_physical_hor_res(lv_disp_t *disp);

    /**
     * 获取显示器的完整/物理垂直分辨率
     * @param disp 指向显示器的指针（为NULL时使用默认显示器）
     * @return 显示器的完整/物理垂直分辨率
     */
    lv_coord_t lv_disp_get_physical_ver_res(lv_disp_t *disp);

    /**
     * 获取相对于完整/物理显示器的水平偏移量
     * @param disp 指向显示器的指针（为NULL时使用默认显示器）
     * @return 相对于完整/物理显示器的水平偏移量
     */
    lv_coord_t lv_disp_get_offset_x(lv_disp_t *disp);

    /**
     * 获取相对于完整/物理显示器的垂直偏移量
     * @param disp 指向显示器的指针（为NULL时使用默认显示器）
     * @return 相对于完整/物理显示器的水平偏移量
     */
    lv_coord_t lv_disp_get_offset_y(lv_disp_t *disp);

    /**
     * 获取显示器的抗锯齿功能是否启用
     * @param disp 指向显示器的指针（为NULL时使用默认显示器）
     * @return true：抗锯齿已启用；false：已禁用
     */
    bool lv_disp_get_antialiasing(lv_disp_t *disp);

    /**
     * 获取显示器的DPI
     * @param disp 指向显示器的指针（为NULL时使用默认显示器）
     * @return 显示器的DPI
     */
    lv_coord_t lv_disp_get_dpi(const lv_disp_t *disp);

    /**
     * 设置此显示器的旋转角度。
     * @param disp 指向显示器的指针（为NULL时使用默认显示器）
     * @param rotation 旋转角度
     */
    void lv_disp_set_rotation(lv_disp_t *disp, lv_disp_rot_t rotation);

    /**
     * Get the current rotation of this display.
     * 获取此显示器的当前旋转角度。
     * @param disp pointer to a display (NULL to use the default display)
     * @param disp 指向显示器的指针（NULL 表示使用默认显示器）
     * @return rotation angle
     * @return 旋转角度
     */
    lv_disp_rot_t lv_disp_get_rotation(lv_disp_t *disp);

    /**
     * Call in the display driver's `flush_cb` function when the flushing is finished
     * 在显示驱动程序的 `flush_cb` 函数中，当刷新完成时调用
     * @param disp_drv pointer to display driver in `flush_cb` where this function is called
     * @param disp_drv 指向调用此函数的 `flush_cb` 中的显示驱动程序的指针
     */
    void /* LV_ATTRIBUTE_FLUSH_READY */ lv_disp_flush_ready(lv_disp_drv_t *disp_drv);

    /**
     * Tell if it's the last area of the refreshing process.
     * 判断是否是刷新过程的最后一个区域。
     * Can be called from `flush_cb` to execute some special display refreshing if needed when all areas area flushed.
     * 可以从 `flush_cb` 调用，在所有区域都已刷新时执行一些特殊的显示刷新（如果需要）。
     * @param disp_drv pointer to display driver
     * @param disp_drv 指向显示驱动程序的指针
     * @return true: it's the last area to flush; false: there are other areas too which will be refreshed soon
     * @return true: 这是最后一个要刷新的区域；false: 还有其他区域即将刷新
     */
    bool /* LV_ATTRIBUTE_FLUSH_READY */ lv_disp_flush_is_last(lv_disp_drv_t *disp_drv);

    /**
     * Get the next display.
     * 获取下一个显示器。
     * @param disp pointer to the current display. NULL to initialize.
     * @param disp 指向当前显示器的指针。NULL 表示初始化。
     * @return the next display or NULL if no more. Give the first display when the parameter is NULL
     * @return 下一个显示器，如果没有更多则为 NULL。当参数为 NULL 时给出第一个显示器
     */
    lv_disp_t *lv_disp_get_next(lv_disp_t *disp);

    /**
     * Get the internal buffer of a display
     * 获取显示器的内部缓冲区
     * @param disp pointer to a display
     * @param disp 指向显示器的指针
     * @return pointer to the internal buffers
     * @return 指向内部缓冲区的指针
     */
    lv_disp_draw_buf_t *lv_disp_get_draw_buf(lv_disp_t *disp);

    void lv_disp_drv_use_generic_set_px_cb(lv_disp_drv_t *disp_drv, lv_img_cf_t cf);

    /**********************
     *      MACROS
     **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
