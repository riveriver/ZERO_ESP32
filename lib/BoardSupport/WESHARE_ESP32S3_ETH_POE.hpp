/*
 * WESHARE_ESP32S3_ETH_POE.h
 *
 * Board configuration for WESHARE ESP32-S3 ETH + PoE
 * Centralized pin definitions and small BoardConfig so you can swap
 * different board headers to retarget the firmware.
 *
 * Usage:
 *  - Include this header in your project: #include "WESHARE_ESP32S3_ETH_POE.h"
 *  - Access pins via the BOARD:: namespace (recommended) or the macros
 *    if you prefer C-style constants.
 *  - You can override any define by passing -D<NAME>=<value> in build flags
 *    (for PlatformIO: build_flags = -DETH_MDC=23 ...), or by editing this file.
 *
 * NOTE:
 *  - The values below are placeholders (-1). Replace them with the
 *    actual pin numbers for your WESHARE board before using, or override
 *    them via build flags. If you know the exact mapping, update the
 *    constexpr values accordingly.
 */

#ifndef WESHARE_ESP32S3_ETH_POE_H
#define WESHARE_ESP32S3_ETH_POE_H

#include "Arduino.h"
#include "esp_log.h"

// Human-readable board name
#define BOARD_NAME_WESHARE "WESHARE_ESP32S3_ETH_POE"

namespace BOARD {

constexpr int32_t RGB_LED = 21;

constexpr int32_t UART0_RX = 44;
constexpr int32_t UART0_TX = 43;

constexpr int32_t USB_DP = 20;
constexpr int32_t USB_DM = 19;

constexpr int32_t SD_MOSI = 6;
constexpr int32_t SD_MISO = 5;
constexpr int32_t SD_CLK  = 7;
constexpr int32_t SD_CS   = 4;

constexpr int32_t ETH_MOSI = 11;
constexpr int32_t ETH_MISO = 12;
constexpr int32_t ETH_SCK  = 13;
constexpr int32_t ETH_CS   = 14;
constexpr int32_t ETH_INT  = 10;
constexpr int32_t ETH_RST  = 9;

constexpr int32_t STEPPER_ENA  = 36;
constexpr int32_t STEPPER_DIR  = 37;
constexpr int32_t STEPPER_PUL  = 38;

// LOW = PRESSED
constexpr int32_t BUTTON_UP  = 16;
constexpr int32_t BUTTON_DOWN  = 18;

//----- Utility helpers -----
struct BoardConfig {
    const char* name;
    // LED
    int32_t rgb_led;
    
    // UART
    int32_t uart0_rx;
    int32_t uart0_tx;

    // USB
    int32_t usb_dp;
    int32_t usb_dm;

    // SD card / SPI-like
    int32_t sd_mosi;
    int32_t sd_miso;
    int32_t sd_clk;
    int32_t sd_cs;

    // Ethernet / SPI for eth module
    int32_t eth_mosi;
    int32_t eth_miso;
    int32_t eth_sck;
    int32_t eth_cs;
    int32_t eth_int;
    int32_t eth_rst;
};

// constexpr instance you can use directly in code: BOARD::cfg.uart0_rx
constexpr BoardConfig cfg = {
    BOARD_NAME_WESHARE,

    // LED
    RGB_LED,

    // UART
    UART0_RX,
    UART0_TX,

    // USB
    USB_DP,
    USB_DM,

    // SD
    SD_MOSI,
    SD_MISO,
    SD_CLK,
    SD_CS,

    // ETH
    ETH_MOSI,
    ETH_MISO,
    ETH_SCK,
    ETH_CS,
    ETH_INT,
    ETH_RST
};
}

#define LOG_EASYLOGGING_ENABLED 1
#ifdef LOG_EASYLOGGING_ENABLED

#include <EasyLogger.h>
/* This LOG_LEVEL can be set to LOG_LEVEL_EMERGENCY, LOG_LEVEL_ALERT, LOG_LEVEL_CRITICAL
   LOG_LEVEL_ERROR, LOG_LEVEL_WARNING, LOG_LEVEL_NOTICE, LOG_LEVEL_INFO, LOG_LEVEL_DEBUG
   in order to filter out the lowest level information.
   If set to LOG_LEVEL_NONE, no logging will be done.
   If not defined the the level will default to LOG_LEVEL_DEBUG. Everything will get logged
*/

#define LOG_LEVEL LOG_LEVEL_DEBUG

/* Use the LOG_FILTER definition with a comma separated list of services you want to show.
   Every service in this list will get logged
*/

#define LOG_FILTER "SETU,SVC1,SVC4"

/* If you define LOG_FILTER_EXCLUDE, then everything will be logged except services
   listed in LOG_FILTER. Effectively it reverses the filter */

#define LOG_FILTER_EXCLUDE

/* LOG_FORMATTING can be set to LOG_FORMATTING_HMS, LOG_FORMATTING_MILLIS or LOG_FORMATTING_NOTIME
   If not defined, the standard will be LOG_FORMAT_HMS */

#define LOG_FORMATTING LOG_FORMATTING_HMS

/* If you want to direct output to a port other than Serial or softserial (eg Serial2) you can define LOG_OUTPUT
   If nothing is defined log will output to Serial */
#define LOG_OUTPUT Serial

#define SYS_TAG "system"
#else
//----- Logging API -----
#define SYS_TAG "system"
#define log_error( tag, format, ... ) ESP_LOGE( tag, format, ... ) 
#define log_warn( tag, format, ... ) ESP_LOGW( tag, format, ... )
#define log_info( tag, format, ... ) ESP_LOGI( tag, format, ... ) 
#define log_debug( tag, format, ... ) ESP_LOGD( tag, format, ... ) 
#define log_verbose( tag, format, ... ) ESP_LOGV( tag, format, ... )
#define logprintf(format, ...) Serial.printf(format, ##__VA_ARGS__)
#define logprintln(msg) Serial.println(msg)
#endif

void init_board();

//----- Led API -----
void led_init_heartbeat();
void led_show_color(uint8_t r, uint8_t g, uint8_t b);
void led_update_heartbeat();

#endif // WESHARE_ESP32S3_ETH_POE_H
