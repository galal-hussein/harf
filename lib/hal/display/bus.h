#ifndef HAL_BUS
#define HAL_BUS

#include "boards.h"

#include <driver/spi_master.h>

#define GPIO_LEVEL_HIGH 1
#define GPIO_LEVEL_LOW 0

#include <stdint.h>

/*
 * @brief bus_init Initializes the SPI device for the EPD.
 *
 */
void bus_init(board_t active_board);

/*
 * @brief bus_delay_ms Waits for the duration of milliseconds.
 *
 * @param ms period time in milliseconds.
 */
void bus_delay_ms(uint16_t ms);

/*
 * @brief bus_reset Send reset sequence to the SPI Bus.
 *
 * @see https://github.com/WeActStudio/WeActStudio.EpaperModule/blob/master/Doc/3.7%20Inch%20Black%26Write/3D7_BW_240X416_8253-DU%20-%20ok(1).c#L78-L86
 */
void bus_reset();

/*
 * @brief bus_wait_busy waits for the BUSY PIN read in two phases, it waits for the PIN
 * to be in Active LOW first and the makes sure its back to HIGH, it uses the timeouts of 1000 ms for the first phase and 3000 ms for the second phase.
 *
 * @param tag The log tag for the busy wait.
 * @return 0 if BUSY PIN is high or ESP_ERR_TIMEOUT error if wait exceeded the timeout.
 *
 */
int16_t bus_wait_busy(char *tag);

/*
 * @brief bus_data Sends data bytes to the SPI device via SPI transaction.
 *
 * @param fb The framebuffer to send.
 * @param size the size of the framebuffer.

 */
void bus_data(const uint8_t *fb, uint16_t size);

/*
 * @brief bus_cmd Sends command to the SPI device via SPI transaction.
 *
 * @param cmd The command to send to the SPI Bus.
 */
void bus_cmd(uint8_t cmd);

/*
 * @brief bus_cmd Sends command and data to the SPI device via SPI transaction.
 *
 * @param cmd The command to send to the SPI Bus.
 * @param data The command's data to send to the SPI Bus.
 * @param size The size of the data sent after the command.
 */
void bus_cmd_data(uint8_t cmd, [[maybe_unused]] const uint8_t *data,
                  [[maybe_unused]] uint16_t size);

#endif
