#include <stdbool.h>
#include <stddef.h>

#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

typedef struct {
    gpio_num_t gpio;
    const char *name;
    bool stable_pressed;
    bool candidate_pressed;
    TickType_t candidate_since;
} button_t;

static const char *TAG = "botones_prueba";
static button_t buttons[] = {
    {.gpio = GPIO_NUM_25, .name = "POWER"},
    {.gpio = GPIO_NUM_26, .name = "TEMP_MAS"},
    {.gpio = GPIO_NUM_27, .name = "TEMP_MENOS"},
};

#define DEBOUNCE_TIME_MS 40

void app_main(void)
{
    uint64_t pin_mask = 0;
    for (size_t i = 0; i < sizeof(buttons) / sizeof(buttons[0]); ++i) {
        pin_mask |= 1ULL << buttons[i].gpio;
    }

    const gpio_config_t config = {
        .pin_bit_mask = pin_mask,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&config));
    ESP_LOGI(TAG, "Botones activos en nivel bajo; GPIO25 POWER, GPIO26 TEMP_MAS, GPIO27 TEMP_MENOS");
    ESP_LOGI(TAG, "Antirrebote por software: %d ms", DEBOUNCE_TIME_MS);

    while (true) {
        const TickType_t now = xTaskGetTickCount();
        for (size_t i = 0; i < sizeof(buttons) / sizeof(buttons[0]); ++i) {
            button_t *button = &buttons[i];
            const bool pressed = gpio_get_level(button->gpio) == 0;
            if (pressed != button->candidate_pressed) {
                button->candidate_pressed = pressed;
                button->candidate_since = now;
            } else if (pressed != button->stable_pressed &&
                       (now - button->candidate_since) >= pdMS_TO_TICKS(DEBOUNCE_TIME_MS)) {
                button->stable_pressed = pressed;
                ESP_LOGI(TAG, "%s %s", button->name, pressed ? "PRESIONADO" : "LIBERADO");
            }
        }
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}
