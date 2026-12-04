#include <stdint.h>
#include <stddef.h>

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_check.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// Pines iniciales para ESP32 DevKit V1; cámbielos si su cableado lo requiere.
#define SHT31_SDA_GPIO GPIO_NUM_21
#define SHT31_SCL_GPIO GPIO_NUM_22
#define SHT31_I2C_ADDRESS 0x44
#define SHT31_I2C_FREQUENCY_HZ 100000

static const char *TAG = "sht31_prueba";
static i2c_master_dev_handle_t sensor;

static uint8_t sht31_crc(const uint8_t *data, size_t length)
{
    uint8_t crc = 0xFF;
    for (size_t i = 0; i < length; ++i) {
        crc ^= data[i];
        for (unsigned bit = 0; bit < 8; ++bit) {
            crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
        }
    }
    return crc;
}

static esp_err_t read_temperature(float *temperature_c)
{
    // Single-shot, alta repetibilidad, sin clock stretching (datasheet: 0x2400).
    const uint8_t command[] = {0x24, 0x00};
    uint8_t response[6];
    ESP_RETURN_ON_ERROR(i2c_master_transmit(sensor, command, sizeof(command), 1000), TAG,
                        "No se pudo iniciar la medicion SHT31");
    vTaskDelay(pdMS_TO_TICKS(20));
    ESP_RETURN_ON_ERROR(i2c_master_receive(sensor, response, sizeof(response), 1000), TAG,
                        "No se pudo leer el SHT31");

    if (sht31_crc(response, 2) != response[2] || sht31_crc(response + 3, 2) != response[5]) {
        return ESP_ERR_INVALID_CRC;
    }

    const uint16_t raw_temperature = ((uint16_t)response[0] << 8) | response[1];
    *temperature_c = -45.0f + (175.0f * (float)raw_temperature / 65535.0f);
    return ESP_OK;
}

void app_main(void)
{
    const i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = SHT31_SDA_GPIO,
        .scl_io_num = SHT31_SCL_GPIO,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus));

    const i2c_device_config_t device_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = SHT31_I2C_ADDRESS,
        .scl_speed_hz = SHT31_I2C_FREQUENCY_HZ,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &device_config, &sensor));
    ESP_LOGI(TAG, "SHT31 listo en I2C 0x%02X; SDA=%d SCL=%d", SHT31_I2C_ADDRESS,
             SHT31_SDA_GPIO, SHT31_SCL_GPIO);
    ESP_LOGI(TAG, "Se reportara solo temperatura; la humedad no se usa en esta version");

    while (true) {
        float temperature_c = 0.0f;
        esp_err_t result = read_temperature(&temperature_c);
        if (result == ESP_OK) {
            ESP_LOGI(TAG, "Temperatura: %.2f C", (double)temperature_c);
        } else {
            ESP_LOGE(TAG, "Fallo de lectura o CRC: %s", esp_err_to_name(result));
        }
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
