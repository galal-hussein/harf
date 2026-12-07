#include "bus.h"

#include "driver/spi_common.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/idf_additions.h"
#include "hal/gpio_types.h"

#include <driver/gpio.h>
#include <driver/spi_master.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <stdint.h>
#include <sys/errno.h>

static spi_device_handle_t epd_device;
static board_t board_config;

static void bus_configure_gpio_direction() {
        ESP_ERROR_CHECK(
            gpio_set_direction(board_config.display_pins.dc, GPIO_MODE_OUTPUT));
        ESP_ERROR_CHECK(gpio_set_direction(board_config.display_pins.res,
                                           GPIO_MODE_OUTPUT));
        ESP_ERROR_CHECK(gpio_set_direction(board_config.display_pins.busy,
                                           GPIO_MODE_INPUT));
}

void bus_init(board_t active_board) {
        board_config = active_board;

        bus_configure_gpio_direction();

        spi_bus_config_t buscfg = {
            .mosi_io_num = active_board.display_pins.mosi,
            .sclk_io_num = active_board.display_pins.sclk,
            .quadhd_io_num = -1,
            .miso_io_num = -1,
            .quadwp_io_num = -1,
            .max_transfer_sz = active_board.spi_max_transfer_size,
        };

        ESP_ERROR_CHECK(
            spi_bus_initialize(active_board.spi_id, &buscfg, SPI_DMA_CH_AUTO));

        // adding the device
        spi_device_interface_config_t epd_cfg = {
            .clock_speed_hz = active_board.display_spi_clock_hz,
            .mode = 0,
            .spics_io_num = active_board.display_pins.cs,
            .queue_size = 1,
        };

        ESP_ERROR_CHECK(
            spi_bus_add_device(active_board.spi_id, &epd_cfg, &epd_device));
}

void bus_delay_ms(uint16_t ms) {
        vTaskDelay(pdMS_TO_TICKS(ms));
}

static unsigned long now_ms() {
        return (unsigned long)(esp_timer_get_time() / 1000);
}

int8_t bus_wait_busy(char *tag) {
        uint32_t start = now_ms();

        // while (gpio_get_level(board_config.display_pins.busy) ==
        //        GPIO_LEVEL_HIGH) {
        //         bus_delay_ms(1);
        //         if (now_ms() - start > 1000) {
        //                 break;
        //         }
        // }

        if (gpio_get_level(board_config.display_pins.busy) == GPIO_LEVEL_LOW) {
                while (gpio_get_level(board_config.display_pins.busy) ==
                       GPIO_LEVEL_LOW) {
                        bus_delay_ms(1);
                }
                if (now_ms() - start > 3000) {
                        ESP_LOGE(BUS_LOG,
                                 "[%s] timed out waiting for BUSY PIN to "
                                 "be back to HIGH",
                                 tag);
                        return -ETIMEDOUT;
                }
        }

        ESP_LOGI(BUS_LOG, "[%lu] Waiting complete: [%s] took [%lu] ms",
                 now_ms(), tag, now_ms() - start);
        return 0;
}

void bus_reset() {
        gpio_set_level(board_config.display_pins.res, GPIO_LEVEL_HIGH);
        bus_delay_ms(100);
        gpio_set_level(board_config.display_pins.res, GPIO_LEVEL_LOW);
        bus_delay_ms(50);
        gpio_set_level(board_config.display_pins.res, GPIO_LEVEL_HIGH);
        bus_delay_ms(100);

        bus_wait_busy("BUS_RES");
}

void bus_cmd(uint8_t cmd, [[maybe_unused]] const uint8_t *data,
             [[maybe_unused]] uint16_t size) {
        gpio_set_level(board_config.display_pins.dc, GPIO_LEVEL_LOW);
        spi_transaction_t cmd_transaction = {.length = 8, .tx_buffer = &cmd};

        ESP_ERROR_CHECK(
            spi_device_polling_transmit(epd_device, &cmd_transaction));

        // sending data for the command
        bus_data(data, size);
}

void bus_data(const uint8_t *fb, uint16_t size) {
        gpio_set_level(board_config.display_pins.dc, GPIO_LEVEL_HIGH);

        const uint8_t *chunck_bf = fb;
        while (size > 0) {
                uint16_t data_size = (size < board_config.spi_max_transfer_size)
                                         ? size
                                         : board_config.spi_max_transfer_size;

                spi_transaction_t data_transaction = {
                    .length = data_size * 8,
                    .tx_buffer = chunck_bf,
                };

                ESP_ERROR_CHECK(
                    spi_device_polling_transmit(epd_device, &data_transaction));

                size -= data_size;
                chunck_bf += data_size;
        }
}
