#ifndef UART_USER_H
#define UART_USER_H

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_err.h"
#include <string.h>

#define UART_NUM_user UART_NUM_1
#define tx_io_user 17
#define rx_io_user 18
#define rts_io_user -1
#define cts_io_user -1

esp_err_t Uart_init();

int uart_send_data(const void *data, size_t len);
int uart_receive_enhanced(int prot, void *data_buf, size_t data_size,
                          char *str_buf, size_t str_size);
esp_err_t Uart_init_user(int port, int rx, int tx);

#endif
