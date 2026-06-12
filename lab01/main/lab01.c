#include <stdio.h>

#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_PIN GPIO_NUM_2
#define BLINK_DELAY_MS 1000

void app_main(void)
{
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    while (1) {
        printf("Hello ESP32!\n");

        gpio_set_level(LED_PIN, 1);
        vTaskDelay(pdMS_TO_TICKS(BLINK_DELAY_MS));

        gpio_set_level(LED_PIN, 0);
        vTaskDelay(pdMS_TO_TICKS(BLINK_DELAY_MS));
    }
}
