
#include <stdio.h>
#include <string.h>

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

static const char *TAG = "I2C_SLAVE";

typedef struct {
    uint32_t length;
    uint8_t data[RX_BUFFER_SIZE];
} rx_message_t;

static QueueHandle_t rx_queue;
static QueueHandle_t tx_queue;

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

static bool i2c_request_callback(
    i2c_slave_dev_handle_t handle,
    const i2c_slave_request_event_data_t *evt_data,
    void *arg)
{
    BaseType_t task_woken = pdFALSE;

    uint8_t request = 1;

    xQueueSendFromISR(tx_queue, &request, &task_woken);

    return task_woken == pdTRUE;
}

static void i2c_slave_task(void *arg)
{
    rx_message_t message;

    const uint8_t response[] = "Hello STM32";

    uint32_t written = 0;
    uint8_t request;

    while (1) {

        if (xQueueReceive(rx_queue, &message, 10 / portTICK_PERIOD_MS)) {

            ESP_LOGI(TAG, "Received %lu bytes:",
                     (unsigned long)message.length);

            ESP_LOG_BUFFER_HEX(TAG, message.data, message.length);
        }

        if (xQueueReceive(tx_queue, &request, 0)) {

            ESP_LOGI(TAG, "Master requested data");

            written = 0;

            esp_err_t err = i2c_slave_write(
                slave_handle,
                response,
                sizeof(response) - 1,
                &written,
                1000
            );

            ESP_LOGI(TAG, "Written: %lu bytes, error: %s",
                     (unsigned long)written,
                     esp_err_to_name(err));
        }
    }
}

void app_main(void)
{
    rx_queue = xQueueCreate(5, sizeof(rx_message_t));
    tx_queue = xQueueCreate(5, sizeof(uint8_t));

    ESP_ERROR_CHECK(rx_queue ? ESP_OK : ESP_ERR_NO_MEM);
    ESP_ERROR_CHECK(tx_queue ? ESP_OK : ESP_ERR_NO_MEM);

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
        .on_request = i2c_request_callback,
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
