
# NimBLE Examples

## Overview

Heavy modifed version of [NimBLE-Security Example](https://github.com/espressif/esp-idf/tree/master/examples/bluetooth/ble_get_started/nimble/NimBLE_Security).

Web UI Client for LED V1: [BLE Controller](https://zsteva.info/bt-on-off-v1.html)

## Try It Yourself

### Set Target

Before project configuration and build, be sure to set the correct chip target using:

``` shell
idf.py set-target <chip_name>
```

For example, if you're using ESP32, then input

``` Shell
idf.py set-target esp32c3
```

### Configure

``` Shell
idf.py menuconfig
```

Check **Example Configuration** menu.

### Build

``` Shell
idf.py build
```

### Flash

``` Shell
idf.py flash
```

### Monitor console

``` Shell
idf.py monitor
```
(To exit the serial monitor, type ``Ctrl-]``.)

See the [Getting Started Guide](https://idf.espressif.com/) for full steps to configure and use ESP-IDF to build projects.


