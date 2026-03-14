#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "driver/uart.h"

#include "AX12A.h"
#include "string.h"

#define RX_PIN              9
#define TX_PIN              8
#define UART_BAUD_RATE      115200

#define PARAM_NUM           0

static const int RX_BUF_SIZE = 1024;

static void uartInit(void) {
    const uart_config_t uart_config = {
        .baud_rate = UART_BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    ESP_ERROR_CHECK(uart_driver_install(UART_NUM_1, RX_BUF_SIZE*2, 0, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(UART_NUM_1, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UART_NUM_1, TX_PIN, RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
}

static int sendData(const char* data)
{
    uint8_t packet[6];
    uint8_t params[3] = {0x0A, 0x0B, 0x0C};
    
    const int len = sizeof(packet);
    createPacket(packet, 0xFE, PING, params, PARAM_NUM);
    //const int len = strlen(data);
    const int txBytes = uart_write_bytes(UART_NUM_1, packet, len);
    printf("Wrote %d bytes\n", txBytes);
    return txBytes;
}

static void tx_task(void *arg)
{
    while (1) {
        sendData("Hello world");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

static void rx_task(void *arg)
{
    uint8_t* data = (uint8_t*) malloc(RX_BUF_SIZE + 1);
    while (1) {
        const int rxBytes = uart_read_bytes(UART_NUM_1, data, RX_BUF_SIZE, 1000 / portTICK_PERIOD_MS);
        if (rxBytes > 0) {
            data[rxBytes] = 0;
            printf("Read %d bytes: ", rxBytes);
            for(uint8_t i = 0; i < rxBytes; i++)
            {
                printf("%#x ", *(data+i));
            }
            printf("\n");
        }
    }
    free(data);
}

void app_main(void)
{
    uartInit();
    xTaskCreate(rx_task, "uart_rx_task", 3072, NULL, configMAX_PRIORITIES - 1, NULL);
    xTaskCreate(tx_task, "uart_tx_task", 3072, NULL, configMAX_PRIORITIES - 2, NULL);
}

