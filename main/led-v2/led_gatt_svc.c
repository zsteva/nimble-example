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

#define TAG "led-v2/led_gatt_svc"

// const ble_uuid16_t led_io_svc_uuid = BLE_UUID16_INIT(0x1810);

// e2c56db5-dffb-48d2-b060-d0f5a71096e0
const ble_uuid128_t led_io_svc_uuid = BLE_UUID128_INIT(0xe0, 0x96, 0x10, 0xa7,
                                                         0xf5, 0xd0, 0x60, 0xb0,
                                                         0xd2, 0x48, 0xfb, 0xdf,
                                                         0xb5, 0x6d, 0xc5, 0xe2);
// data hodler
uint8_t led_chr_val[1] = {0};

uint16_t led_chr_val_handle;

//const ble_uuid128_t led_chr_uuid =
//    BLE_UUID128_INIT(0x23, 0xd1, 0xbc, 0xea, 0x5f, 0x78, 0x23, 0x15, 0xde, 0xef,
//                     0x12, 0x12, 0x25, 0x15, 0x00, 0x00);

// e2c56db5-dffb-48d2-b060-d0f5a71096e1
const ble_uuid128_t led_chr_uuid = BLE_UUID128_INIT(0xe1, 0x96, 0x10, 0xa7,
                                                     0xf5, 0xd0, 0x60, 0xb0,
                                                     0xd2, 0x48, 0xfb, 0xdf,
                                                     0xb5, 0x6d, 0xc5, 0xe2);
int led_chr_recv(uint8_t *data, int len);

// return (pointer to data and len)
int led_chr_send(uint8_t **data, int *len);

int led_chr_access(uint16_t conn_handle, uint16_t attr_handle,
                   struct ble_gatt_access_ctxt *ctxt, void *arg)
{
    int rc = 0;

    /* Handle access events */
    switch (ctxt->op) {

    /* Write characteristic event */
    case BLE_GATT_ACCESS_OP_WRITE_CHR:
        /* Verify connection handle */
        if (conn_handle != BLE_HS_CONN_HANDLE_NONE) {
            ESP_LOGI(TAG, "characteristic write; conn_handle=%d attr_handle=%d",
                     conn_handle, attr_handle);
        } else {
            ESP_LOGI(TAG, "characteristic write by nimble stack; attr_handle=%d",
                     attr_handle);
        }

        /* Verify attribute handle */
        if (attr_handle == led_chr_val_handle) {

            rc = led_chr_recv(ctxt->om->om_data, ctxt->om->om_len);
            if (!rc) {
                return rc;
            }
            goto error;

        }
        goto error;

    /* Read characteristic event */
    case BLE_GATT_ACCESS_OP_READ_CHR:
        /* Verify connection handle */
        if (conn_handle != BLE_HS_CONN_HANDLE_NONE) {
            ESP_LOGI(TAG, "characteristic read; conn_handle=%d attr_handle=%d",
                     conn_handle, attr_handle);
        } else {
            ESP_LOGI(TAG, "characteristic read by nimble stack; attr_handle=%d",
                     attr_handle);
        }

        /* Verify attribute handle */
        if (attr_handle == led_chr_val_handle) {

            uint8_t *ret_data;
            int ret_len;

            rc = led_chr_send(&ret_data, &ret_len);
            if (rc != 0) {
                // XXX
                return rc;
            }

            ESP_LOGI(TAG, "led_chr_send ret: data: %02x len: %d", ret_data[0], ret_len);

            /* Update access buffer value */
            rc = os_mbuf_append(ctxt->om, ret_data, ret_len);

            return rc == 0 ? 0 : BLE_ATT_ERR_INSUFFICIENT_RES;
        }
        goto error;


    /* Unknown event */
    default:
        goto error;
    }

error:
    ESP_LOGE(TAG, "unexpected access operation to led characteristic, opcode: %d",
             ctxt->op);
    return BLE_ATT_ERR_UNLIKELY;
}

int led_chr_recv(uint8_t *data, int len)
{
    /* Verify access buffer length */
    if (len == 1) {
        // save value
        led_chr_val[0] = data[0];

        /* Turn the LED on or off according to the operation bit */
        if (data[0]) {
            led_on();
            ESP_LOGI(TAG, "led turned on!");
        } else {
            led_off();
            ESP_LOGI(TAG, "led turned off!");
        }
    } else {
        return 1;
    }

    return 0;
}

int led_chr_send(uint8_t **data, int *len)
{
    ESP_LOGI(TAG, "led state readed!");

    // return holding buffer
    *data = led_chr_val;
    *len = 1;

    return 0;
}


