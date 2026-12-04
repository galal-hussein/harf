#ifndef HAL_EPD_IO
#define HAL_EPD_IO

#include <driver/spi_master.h>

typedef enum {
        ESP32S3_DEVKIT,
        ESP32S3_XIAO,
} epd_host_t;

#define GPIO_ESP32S3_SCLK 12 // CLK/SCL
#define GPIO_ESP32S3_MOSI 11 // DIN/SDA
#define GPIO_ESP32S3_CS 10
#define GPIO_ESP32S3_DC 9 // data or command
#define GPIO_ESP32S3_RES 16
#define GPIO_ESP32S3_BUSY 17

#define GPIO_XIAOS3_SCLK 7 // D8
#define GPIO_XIAOS3_MOSI 9 // D10
#define GPIO_XIAOS3_CS 1   // D0
#define GPIO_XIAOS3_DC 2   // D1
#define GPIO_XIAOS3_RES 4  // D3
#define GPIO_XIAOS3_BUSY 5 // D4

#define GPIO_LEVEL_HIGH 1
#define GPIO_LEVEL_LOW 0

#ifdef ESP32S3_BOARD_USED
#define GPIO_SCLK GPIO_ESP32S3_SCLK
#define GPIO_MOSI GPIO_ESP32S3_MOSI
#define GPIO_CS GPIO_ESP32S3_CS
#define GPIO_DC GPIO_ESP32S3_DC
#define GPIO_RES GPIO_ESP32S3_RES
#define GPIO_BUSY GPIO_ESP32S3_BUSY
#define SPI_MAX_TRANSFER_SIZE 4092
#elifdef XIAOS3_BOARD_USED
#define GPIO_SCLK GPIO_XIAOS3_SCLK
#define GPIO_MOSI GPIO_XIAOS3_MOSI
#define GPIO_CS GPIO_XIAOS3_CS
#define GPIO_DC GPIO_XIAOS3_DC
#define GPIO_RES GPIO_XIAOS3_RES
#define GPIO_BUSY GPIO_XIAOS3_BUSY
#define SPI_MAX_TRANSFER_SIZE 4092
#else
#error "No board selected"
#endif

// UC8253 WeAct 3.7 EPD
#define ESP32S3_HOST SPI2_HOST
#define UC8253_SPI_CLOCK_HZ (4 * 1000 * 1000)

#include <stdint.h>

/*
 * @brief epd_io_init Initializes the SPI device for the EPD.
 *
 */
void epd_io_init(void);

/*
 * @brief epd_io_delay_ms Waits for the duration of milliseconds.
 *
 * @param ms period time in milliseconds.
 */
void epd_io_delay_ms(uint16_t ms);

/*
 * @brief epd_io_reset Send reset sequence to the SPI Bus.
 *
 * @see https://github.com/WeActStudio/WeActStudio.EpaperModule/blob/master/Doc/3.7%20Inch%20Black%26Write/3D7_BW_240X416_8253-DU%20-%20ok(1).c#L78-L86
 */
void epd_io_reset(void);

/*
 * @brief epd_io_wait_busy Blocks until the BUSY PIN is High.
 */
void epd_io_wait_busy();

/*
 * @brief epd_io_data Sends data bytes to the SPI device via SPI transaction.
 *
 * @param fb The framebuffer to send.
 * @param size the size of the framebuffer.

 */
void epd_io_data(const uint8_t *fb, uint16_t size);

/*
 * @brief epd_io_cmd Sends command to the SPI device via SPI transaction.
 *
 * @param cmd The command to send to the SPI Bus.
 */
void epd_io_cmd(uint8_t cmd);

/*
 * @brief epd_io_cmd_with_busy_wait Sends command to the SPI device via SPI transaction and blocks on HIGH BUSY PIN.
 *
 * @param cmd The command to send to the SPI Bus.
 */
void epd_io_cmd_with_busy_wait(uint8_t cmd);

#endif
