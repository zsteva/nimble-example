/*
 * SPDX-FileCopyrightText: 2024-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */

#include "esp_log.h"

/* NimBLE stack APIs */
#include "host/ble_hs.h"
#include "host/ble_uuid.h"
#include "host/util/util.h"
#include "nimble/ble.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"

#include "led.h"
#include "led_gatt_svc.h"

#define TAG "led/led_gatt_svc"

// const ble_uuid16_t led_io_svc_uuid = BLE_UUID16_INIT(0x1810);

// e2c56db5-dffb-48d2-b060-d0f5a71096e0
const ble_uuid128_t led_io_svc_uuid = BLE_UUID128_INIT(0xe0, 0x96, 0x10, 0xa7,
                                                         0xf5, 0xd0, 0x60, 0xb0,
                                                         0xd2, 0x48, 0xfb, 0xdf,
                                                         0xb5, 0x6d, 0xc5, 0xe2);
uint16_t led_chr_val_handle;

//const ble_uuid128_t led_chr_uuid =
//    BLE_UUID128_INIT(0x23, 0xd1, 0xbc, 0xea, 0x5f, 0x78, 0x23, 0x15, 0xde, 0xef,
//                     0x12, 0x12, 0x25, 0x15, 0x00, 0x00);

// e2c56db5-dffb-48d2-b060-d0f5a71096e1
const ble_uuid128_t led_chr_uuid = BLE_UUID128_INIT(0xe1, 0x96, 0x10, 0xa7,
                                                     0xf5, 0xd0, 0x60, 0xb0,
                                                     0xd2, 0x48, 0xfb, 0xdf,
                                                     0xb5, 0x6d, 0xc5, 0xe2);

int led_chr_access(uint16_t conn_handle, uint16_t attr_handle,
                   struct ble_gatt_access_ctxt *ctxt, void *arg)
{
    /* Local variables */
    int rc = 0;

    /* Handle access events */
    /* Note: LED characteristic is write only */
    switch (ctxt->op) {

    /* Write characteristic event */
    case BLE_GATT_ACCESS_OP_WRITE_CHR:
        /* Verify connection handle */
        if (conn_handle != BLE_HS_CONN_HANDLE_NONE) {
            ESP_LOGI(TAG, "characteristic write; conn_handle=%d attr_handle=%d",
                     conn_handle, attr_handle);
        } else {
            ESP_LOGI(TAG,
                     "characteristic write by nimble stack; attr_handle=%d",
                     attr_handle);
        }

        /* Verify attribute handle */
        if (attr_handle == led_chr_val_handle) {
            /* Verify access buffer length */
            if (ctxt->om->om_len == 1) {
                /* Turn the LED on or off according to the operation bit */
                if (ctxt->om->om_data[0]) {
                    led_on();
                    ESP_LOGI(TAG, "led turned on!");
                } else {
                    led_off();
                    ESP_LOGI(TAG, "led turned off!");
                }
            } else {
                goto error;
            }
            return rc;
        }
        goto error;

    /* Unknown event */
    default:
        goto error;
    }

error:
    ESP_LOGE(TAG,
             "unexpected access operation to led characteristic, opcode: %d",
             ctxt->op);
    return BLE_ATT_ERR_UNLIKELY;
}

