#include "driver/gpio.h"
#include "driver/rmt_encoder.h"
#include "driver/rmt_tx.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// La salida va a la etapa de manejo IR, no directamente a los LED.
#define IR_TX_GPIO GPIO_NUM_32
#define IR_CARRIER_HZ 38000
#define RMT_RESOLUTION_HZ 1000000

static const char *TAG = "emisores_ir_prueba";
static rmt_channel_handle_t tx_channel;
static rmt_encoder_handle_t copy_encoder;

// Ráfaga de diagnóstico estilo NEC. No es una orden válida para el aire.
static const rmt_symbol_word_t test_burst[] = {
    {.duration0 = 9000, .level0 = 1, .duration1 = 4500, .level1 = 0},
    {.duration0 = 560, .level0 = 1, .duration1 = 560, .level1 = 0},
    {.duration0 = 560, .level0 = 1, .duration1 = 1690, .level1 = 0},
    {.duration0 = 560, .level0 = 1, .duration1 = 20000, .level1 = 0},
};

static void init_transmitter(void)
{
    const rmt_tx_channel_config_t channel_config = {
        .gpio_num = IR_TX_GPIO,
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = RMT_RESOLUTION_HZ,
        .mem_block_symbols = 64,
        .trans_queue_depth = 2,
    };
    ESP_ERROR_CHECK(rmt_new_tx_channel(&channel_config, &tx_channel));

    const rmt_copy_encoder_config_t encoder_config = {0};
    ESP_ERROR_CHECK(rmt_new_copy_encoder(&encoder_config, &copy_encoder));

    const rmt_carrier_config_t carrier_config = {
        .frequency_hz = IR_CARRIER_HZ,
        .duty_cycle = 0.33f,
        .flags.polarity_active_low = false,
    };
    ESP_ERROR_CHECK(rmt_apply_carrier(tx_channel, &carrier_config));
    ESP_ERROR_CHECK(rmt_enable(tx_channel));
}

void app_main(void)
{
    init_transmitter();
    ESP_LOGI(TAG, "RMT listo en GPIO%d, portadora %d Hz", IR_TX_GPIO, IR_CARRIER_HZ);
    ESP_LOGW(TAG, "La trama es solo de diagnostico; no controla el aire acondicionado");
    ESP_LOGI(TAG, "Conecte los tres emisores a su etapa de manejo, cada LED con su propia resistencia");

    const rmt_transmit_config_t tx_config = {.loop_count = 0};
    while (true) {
        ESP_ERROR_CHECK(rmt_transmit(tx_channel, copy_encoder, test_burst, sizeof(test_burst), &tx_config));
        ESP_ERROR_CHECK(rmt_tx_wait_all_done(tx_channel, 1000));
        ESP_LOGI(TAG, "Rafaga de prueba transmitida; revise los tres emisores con un receptor IR");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
