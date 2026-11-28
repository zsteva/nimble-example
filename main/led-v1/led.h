/*
 * SPDX-FileCopyrightText: 2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */
#ifndef __LED_H
#define __LED_H

uint8_t get_led_state(void);
void led_on(void);
void led_off(void);
void led_init(void);

#endif // !__LED_H
