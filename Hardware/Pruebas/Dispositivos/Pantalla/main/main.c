#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_check.h"
#include "esp_err.h"
#include "esp_heap_caps.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_st7789.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

// Valores iniciales de ejemplo para un ST7789 SPI. Ajustar al módulo real.
#define LCD_PIN_MOSI GPIO_NUM_23
#define LCD_PIN_SCLK GPIO_NUM_18
#define LCD_PIN_CS GPIO_NUM_27
#define LCD_PIN_DC GPIO_NUM_16
#define LCD_PIN_RST GPIO_NUM_17
#define LCD_PIN_BL GPIO_NUM_4
#define LCD_BL_ON_LEVEL 1
#define LCD_H_RES 240
#define LCD_V_RES 320
#define LCD_LINES_PER_DRAW 32

static const char *TAG = "pantalla_prueba";
static esp_lcd_panel_handle_t panel;
static SemaphoreHandle_t color_transfer_done;

static bool on_color_transfer_done(esp_lcd_panel_io_handle_t io,
                                   esp_lcd_panel_io_event_data_t *event_data,
                                   void *user_context)
{
    (void)io;
    (void)event_data;
    BaseType_t higher_priority_task_woken = pdFALSE;
    xSemaphoreGiveFromISR((SemaphoreHandle_t)user_context, &higher_priority_task_woken);
    return higher_priority_task_woken == pdTRUE;
}

static void fill_color(uint16_t color)
{
    uint16_t *line = heap_caps_malloc(LCD_H_RES * LCD_LINES_PER_DRAW * sizeof(uint16_t),
                                     MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    ESP_ERROR_CHECK(line ? ESP_OK : ESP_ERR_NO_MEM);
    for (size_t i = 0; i < LCD_H_RES * LCD_LINES_PER_DRAW; ++i) {
        line[i] = color;
    }
    for (int y = 0; y < LCD_V_RES; y += LCD_LINES_PER_DRAW) {
        const int end_y = (y + LCD_LINES_PER_DRAW > LCD_V_RES) ? LCD_V_RES : y + LCD_LINES_PER_DRAW;
        ESP_ERROR_CHECK(esp_lcd_panel_draw_bitmap(panel, 0, y, LCD_H_RES, end_y, line));
        ESP_ERROR_CHECK(xSemaphoreTake(color_transfer_done, pdMS_TO_TICKS(1000)) == pdTRUE
                            ? ESP_OK
                            : ESP_ERR_TIMEOUT);
    }
    free(line);
}

void app_main(void)
{
    ESP_ERROR_CHECK(gpio_set_direction(LCD_PIN_BL, GPIO_MODE_OUTPUT));
    ESP_ERROR_CHECK(gpio_set_level(LCD_PIN_BL, LCD_BL_ON_LEVEL));
    color_transfer_done = xSemaphoreCreateBinary();
    ESP_ERROR_CHECK(color_transfer_done ? ESP_OK : ESP_ERR_NO_MEM);

    const spi_bus_config_t bus_config = {
        .sclk_io_num = LCD_PIN_SCLK,
        .mosi_io_num = LCD_PIN_MOSI,
        .miso_io_num = GPIO_NUM_NC,
        .quadwp_io_num = GPIO_NUM_NC,
        .quadhd_io_num = GPIO_NUM_NC,
        .max_transfer_sz = LCD_H_RES * LCD_LINES_PER_DRAW * sizeof(uint16_t),
    };
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &bus_config, SPI_DMA_CH_AUTO));

    const esp_lcd_panel_io_spi_config_t io_config = {
        .dc_gpio_num = LCD_PIN_DC,
        .cs_gpio_num = LCD_PIN_CS,
        .pclk_hz = 26 * 1000 * 1000,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
        .spi_mode = 0,
        .trans_queue_depth = 4,
        .on_color_trans_done = on_color_transfer_done,
        .user_ctx = color_transfer_done,
    };
    esp_lcd_panel_io_handle_t io;
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)SPI2_HOST, &io_config, &io));

    const esp_lcd_panel_dev_config_t panel_config = {
        .reset_gpio_num = LCD_PIN_RST,
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
        .bits_per_pixel = 16,
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_st7789(io, &panel_config, &panel));
    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel));
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel));
    ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel, true));

    ESP_LOGI(TAG, "ST7789 inicializado: %dx%d; MOSI=%d SCLK=%d CS=%d DC=%d RST=%d BL=%d",
             LCD_H_RES, LCD_V_RES, LCD_PIN_MOSI, LCD_PIN_SCLK, LCD_PIN_CS, LCD_PIN_DC,
             LCD_PIN_RST, LCD_PIN_BL);
    ESP_LOGI(TAG, "Mostrando barras de color. Si la imagen no encaja, revise resolucion, offsets y orientacion del modulo.");

    static const uint16_t colors[] = {0xF800, 0x07E0, 0x001F, 0xFFFF, 0x0000, 0xFFE0};
    size_t color_index = 0;
    while (true) {
        fill_color(colors[color_index]);
        ESP_LOGI(TAG, "Patron de color %u", (unsigned)color_index);
        color_index = (color_index + 1) % (sizeof(colors) / sizeof(colors[0]));
        vTaskDelay(pdMS_TO_TICKS(1200));
    }
}
