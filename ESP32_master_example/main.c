
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/i2c_master.h"
#include "esp_log.h"
#include "esp_err.h"

#define I2C_MASTER_SDA       GPIO_NUM_21
#define I2C_MASTER_SCL       GPIO_NUM_22

#define I2C_MASTER_FREQ      100000
#define STM32_SLAVE_ADDR     0x69

#define CMD_GET_LENGTH       0x51
#define CMD_GET_DATA         0x52

#define MAX_DATA_LENGTH      64

static const char *TAG = "ESP32_I2C";

static i2c_master_bus_handle_t bus_handle;
static i2c_master_dev_handle_t stm32_handle;

static void i2c_master_init(void)
{
    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = I2C_MASTER_SDA,
        .scl_io_num = I2C_MASTER_SCL,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };

    ESP_ERROR_CHECK(
        i2c_new_master_bus(&bus_config, &bus_handle)
    );

    i2c_device_config_t dev_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = STM32_SLAVE_ADDR,
        .scl_speed_hz = I2C_MASTER_FREQ,
    };

    ESP_ERROR_CHECK(
        i2c_master_bus_add_device(
            bus_handle,
            &dev_config,
            &stm32_handle
        )
    );
}

static esp_err_t stm32_read_command(
    uint8_t command,
    uint8_t *buffer,
    size_t length
)
{
    return i2c_master_transmit_receive(
        stm32_handle,
        &command,
        1,
        buffer,
        length,
        1000
    );
}


void app_main(void)
{
    i2c_master_init();

    uint8_t message_length = 0;
    uint8_t received_data[MAX_DATA_LENGTH + 1] = {0};

    while (1)
    {
        
        ESP_LOGI(TAG, "Requesting message length...");

        esp_err_t ret = stm32_read_command(
            CMD_GET_LENGTH,
            &message_length,
            1
        );

        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "Length request failed: %s",
                     esp_err_to_name(ret));

            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }

        ESP_LOGI(TAG, "Message length: %u", message_length);



        if (message_length == 0 ||
            message_length > MAX_DATA_LENGTH)
        {
            ESP_LOGE(TAG, "Invalid message length");

            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }



        ESP_LOGI(TAG, "Requesting message data...");

        ret = stm32_read_command(
            CMD_GET_DATA,
            received_data,
            message_length
        );

        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "Data request failed: %s",
                     esp_err_to_name(ret));

            vTaskDelay(pdMS_TO_TICKS(1000));
            continue;
        }


        received_data[message_length] = '\0';

        ESP_LOGI(TAG, "Received: %s", (char *)received_data);

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}