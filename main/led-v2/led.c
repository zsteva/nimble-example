/*
 * SPDX-FileCopyrightText: 2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */

#include "esp_log.h"
#include "driver/gpio.h"
#include "sdkconfig.h"

#include "led.h"

#define TAG "led-v2/led"

static uint8_t led_state;

uint8_t get_led_state(void) {
    return led_state;
}

void led_on(void) {
    gpio_set_level(CONFIG_BLINK_GPIO, false);
}

void led_off(void) {
    gpio_set_level(CONFIG_BLINK_GPIO, true);
}

void led_init(void) {
    ESP_LOGI(TAG, "example configured to blink gpio led!");

    gpio_reset_pin(CONFIG_BLINK_GPIO);

    /* Set the GPIO as a push/pull output */
    gpio_set_direction(CONFIG_BLINK_GPIO, GPIO_MODE_OUTPUT);

    led_off();
}

