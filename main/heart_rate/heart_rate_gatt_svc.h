/*
 * SPDX-FileCopyrightText: 2024-2025 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */
#ifndef __HEART_RATE_GATT_SVC_H
#define __HEART_RATE_GATT_SVC_H

/* NimBLE stack APIs */
#include "host/ble_hs.h"
#include "host/ble_uuid.h"
#include "host/util/util.h"
#include "nimble/ble.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"


int heart_rate_chr_access(uint16_t conn_handle, uint16_t attr_handle,
                                 struct ble_gatt_access_ctxt *ctxt, void *arg);

extern const ble_uuid16_t heart_rate_svc_uuid;

extern uint8_t heart_rate_chr_val[2];
extern uint16_t heart_rate_chr_val_handle;
extern const ble_uuid16_t heart_rate_chr_uuid;

extern uint16_t heart_rate_chr_conn_handle;
extern bool heart_rate_chr_conn_handle_inited;
extern bool heart_rate_ind_status;

#define HEART_RATE_GATT_SVR_SVCS() \
    {.type = BLE_GATT_SVC_TYPE_PRIMARY, \
     .uuid = &heart_rate_svc_uuid.u, \
     .characteristics = \
         (struct ble_gatt_chr_def[]){ \
             {/* Heart rate characteristic */ \
              .uuid = &heart_rate_chr_uuid.u, \
              .access_cb = heart_rate_chr_access, \
              .flags = BLE_GATT_CHR_F_READ | BLE_GATT_CHR_F_INDICATE | \
                       BLE_GATT_CHR_F_READ_ENC, \
              .val_handle = &heart_rate_chr_val_handle}, \
             { \
                 0, /* No more characteristics in this service. */ \
             }}, \
    }

void send_heart_rate_indication(void);

#endif // !__HEART_RATE_GATT_SVC_H
