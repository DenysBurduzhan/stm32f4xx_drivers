

#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

#include "driver/i2c_slave.h"
#include "esp_log.h"
#include "esp_check.h"

#define I2C_SLAVE_SDA       GPIO_NUM_21
#define I2C_SLAVE_SCL       GPIO_NUM_22
#define I2C_SLAVE_ADDRESS   0x69

#define RX_BUFFER_SIZE      64

#define COMMAND_READ_LEN    0x51
#define COMMAND_READ_DATA   0x52

static const char *TAG = "I2C_SLAVE";

typedef struct {
    uint32_t length;
    uint8_t data[RX_BUFFER_SIZE];
} rx_message_t;

static QueueHandle_t rx_queue;

static i2c_slave_dev_handle_t slave_handle;



static bool i2c_receive_callback(
    i2c_slave_dev_handle_t handle,
    const i2c_slave_rx_done_event_data_t *evt_data,
    void *arg)
{
    BaseType_t task_woken = pdFALSE;

    rx_message_t message;

    message.length = evt_data->length;

    if (message.length > RX_BUFFER_SIZE) {
        message.length = RX_BUFFER_SIZE;
    }

    memcpy(message.data, evt_data->buffer, message.length);

    xQueueSendFromISR(rx_queue, &message, &task_woken);

    return task_woken == pdTRUE;
}


static void I2C_PrepareResponse(
    const uint8_t *data,
    uint32_t len)
{
    uint32_t written = 0;

    esp_err_t err = i2c_slave_write(
        slave_handle,
        data,
        len,
        &written,
        1000
    );

    ESP_LOGI(TAG, "Prepared %lu / %lu bytes, status: %s",
             (unsigned long)written,
             (unsigned long)len,
             esp_err_to_name(err));
}


static void i2c_slave_task(void *arg)
{
    rx_message_t message;

    const uint8_t response[] = "Hello STM32\n";
    const uint8_t response_len = sizeof(response) - 1;

    while (1) {

        if (xQueueReceive(rx_queue, &message, portMAX_DELAY)) {

            ESP_LOGI(TAG, "Received command: 0x%02X",
                     message.data[0]);

            if (message.length != 1) {
                ESP_LOGW(TAG, "Unexpected command length");
                continue;
            }

            switch (message.data[0]) {

                case COMMAND_READ_LEN:

                    ESP_LOGI(TAG, "Preparing message length");

                    I2C_PrepareResponse(
                        &response_len,
                        1
                    );

                    break;

                case COMMAND_READ_DATA:

                    ESP_LOGI(TAG, "Preparing message");

                    I2C_PrepareResponse(
                        response,
                        response_len
                    );

                    break;

                default:

                    ESP_LOGW(TAG, "Unknown command");

                    break;
            }
        }
    }
}

void app_main(void)
{
    rx_queue = xQueueCreate(5, sizeof(rx_message_t));

    ESP_ERROR_CHECK(rx_queue ? ESP_OK : ESP_ERR_NO_MEM);

    i2c_slave_config_t slave_config = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = I2C_SLAVE_SDA,
        .scl_io_num = I2C_SLAVE_SCL,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .slave_addr = I2C_SLAVE_ADDRESS,
        .addr_bit_len = I2C_ADDR_BIT_LEN_7,
        .send_buf_depth = 128,
        .receive_buf_depth = 128,
    };

    ESP_ERROR_CHECK(
        i2c_new_slave_device(&slave_config, &slave_handle)
    );

    i2c_slave_event_callbacks_t callbacks = {
        .on_receive = i2c_receive_callback,
    };

    ESP_ERROR_CHECK(
        i2c_slave_register_event_callbacks(
            slave_handle,
            &callbacks,
            NULL
        )
    );

    ESP_LOGI(TAG, "I2C Slave started!");
    ESP_LOGI(TAG, "Address: 0x%02X", I2C_SLAVE_ADDRESS);

    xTaskCreate(
        i2c_slave_task,
        "i2c_slave_task",
        4096,
        NULL,
        5,
        NULL
    );
}
