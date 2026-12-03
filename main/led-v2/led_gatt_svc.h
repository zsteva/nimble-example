/*
 * SPDX-FileCopyrightText: 2024-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */
#ifndef __LED_GATT_SVC_H
#define __LED_GATT_SVC_H

/* NimBLE stack APIs */
#include "host/ble_hs.h"
#include "host/ble_uuid.h"
#include "host/util/util.h"
#include "nimble/ble.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"

#include "gatt_svc.h"

int led_chr_access(uint16_t conn_handle, uint16_t attr_handle,
                          struct ble_gatt_access_ctxt *ctxt, void *arg);

// extern const ble_uuid16_t led_io_svc_uuid;
extern const ble_uuid128_t led_io_svc_uuid;
extern uint16_t led_chr_val_handle;
extern const ble_uuid128_t led_chr_uuid;

#define LED_GATT_SVR_SVCS() \
    { \
        .type = BLE_GATT_SVC_TYPE_PRIMARY, \
        .uuid = &led_io_svc_uuid.u, \
        .characteristics = \
            (struct ble_gatt_chr_def[]){ \
                /* LED characteristic */ \
                {.uuid = &led_chr_uuid.u, \
                 .access_cb = led_chr_access, \
                 .flags = BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_WRITE_ENC \
                            | BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_READ_ENC, \
                 .val_handle = &led_chr_val_handle}, \
                {0}}, \
    }

#endif // !__LED_GATT_SVC_H

