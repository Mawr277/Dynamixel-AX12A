#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "driver/uart.h"

#include "AX12A.h"
#include "string.h"

#define TX_PIN              8
#define RX_PIN              9
#define DIR_PIN             10
// Michał -> DIR_PIN to pin do sterowania kierunkiem transmisji, wymagany do half-duplex. 
// Gdy DIR_PIN ma wysoki stan = tryb NADAWANIA
// Gdy DIR_PIN ma niski stan = tryb ODBIORU
#define UART_BAUD_RATE      1000000
// Michał -> Baud rate dla serw Dynamixel AX-12A wynosi od 7,843 kbps do 1Mbps. 
// Czemu był ustawiony na 115200?

#define PARAM_NUM           0
// Michał -> PARAM_NUM to liczba parametrów do wysłania w pakiecie. Dla Pinga jest zerem.
#define TARGET_SERVO_ID            0xFE
// Michał -> TARGET_ID to ID serwa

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
    // Michał -> uart_set_pin ustawia piny dla TX i RX jako DIR
    ESP_ERROR_CHECK(uart_set_mode(UART_NUM_1, UART_MODE_RS485_HALF_DUPLEX));
    // Michał -> uart_set_mode ustawia tryb pracy UART na half-duplex
}
/*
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
*/

static void sendPing(void)
{
    uint8_t packet[6];
    createPacket(packet, TARGET_SERVO_ID, PING, NULL, 0);
    // uint8_t params[3] = {0x0A, 0x0B, 0x0C};
    
    const int txBytes = uart_write_bytes(UART_NUM_1, packet, sizeof(packet));
    printf("Wyslano PING: %d bajtow do ID: %#x\n", txBytes, TARGET_SERVO_ID);
}

static void tx_task(void *arg)
{
    while (1) {
        sendPing();
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

static void rx_task(void *arg)
{
    uint8_t* data = (uint8_t*) malloc(RX_BUF_SIZE + 1);
    while (1) {
        // Michał -> uart_read_bytes jest blokujące, więc czeka aż coś przyjdzie. 
        const int rxBytes = uart_read_bytes(UART_NUM_1, data, RX_BUF_SIZE, pdMS_TO_TICKS(1000));
        if (rxBytes > 0) {
            printf("Odebrano %d bajtow: ", rxBytes);
            for(uint8_t i = 0; i < rxBytes; i++)
            {
                printf("%02x ", data[i]);
            }
            printf("\n");
        }
    }
    free(data);
}

void app_main(void)
{
    uartInit();
    // Michał -> nasłuch ma większy priorytet niż nadawanie :)
    xTaskCreate(rx_task, "uart_rx_task", 3072, NULL, configMAX_PRIORITIES - 1, NULL);
    xTaskCreate(tx_task, "uart_tx_task", 3072, NULL, configMAX_PRIORITIES - 2, NULL);
}
