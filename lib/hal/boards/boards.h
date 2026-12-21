#ifndef HAL_BOARDS
#define HAL_BOARDS

#include "hal/spi_types.h"

#include <stdint.h>

typedef struct {
        uint8_t mosi;
        uint8_t sclk;
        uint8_t cs;
        uint8_t dc;
        uint8_t res;
        uint8_t busy;
} display_pins_t;

typedef struct {
        uint8_t front_back;
        uint8_t front_select;
        uint8_t front_left;
        uint8_t front_right;
} buttons_pins_t;

typedef struct {
        char name[32];
        uint16_t display_width;
        uint16_t display_height;
        uint16_t buffer_size;
        uint32_t display_spi_clock_hz;
        display_pins_t display_pins;
        uint8_t spi_id;
        uint16_t spi_max_transfer_size;
        buttons_pins_t buttons_pins;
} board_t;

#endif

// ESP32-S3 Devkit-C1 Board, UC8253 WeAct 3.7 240x416.
constexpr board_t harf_s3 = {
    "HARF_ESP32S3",
    240,
    416,
    416 * 240 / 8,
    4 * 1000 * 1000,
    {
        .dc = 9,
        .cs = 10,
        .mosi = 11,
        .sclk = 12,
        .res = 16,
        .busy = 17,
    },
    SPI2_HOST,
    4092,
    {
        .front_back = 1,
        .front_select = 0,
        .front_left = 21,
        .front_right = 22,

    },

};

// Seeed XIAO ESP32S3 Board, UC8253 WeAct 3.7 240x416.
constexpr board_t harf_xiao_s3 = {
    "HARF_XIAO_S3",
    240,
    416,
    416 * 240 / 8,
    4 * 1000 * 1000,
    {
        .dc = 2,
        .cs = 1,
        .mosi = 9,
        .sclk = 7,
        .res = 4,
        .busy = 5,
    },
    SPI2_HOST,
    4092,
    {
        .front_back = 1,
        .front_select = 0,
        .front_left = 21,
        .front_right = 22,

    },

};

// ESP32-C3 SuperMini Board, UC8253 WeAct 3.7 240x416
constexpr board_t harf_c3 = {
    "HARF_ESP32C3",
    240,
    416,
    416 * 240 / 8,
    4 * 1000 * 1000,
    {
        .dc = 3,
        .cs = 10,
        .mosi = 7,
        .sclk = 6,
        .res = 4,
        .busy = 5,
    },
    SPI2_HOST,
    4092,
    {
        .front_back = 1,
        .front_select = 0,
        .front_left = 21,
        .front_right = 22,

    },
};
