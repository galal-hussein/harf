#include "epd_io.h"

#include "driver/spi_common.h"
#include "esp_err.h"
#include "freertos/idf_additions.h"
#include "hal/gpio_types.h"

#include <driver/gpio.h>
#include <driver/spi_master.h>
#include <freertos/FreeRTOS.h>
#include <stdint.h>

static void epd_io_configure_gpio_direction() {
        gpio_set_direction(GPIO_DC, GPIO_MODE_OUTPUT);
        gpio_set_direction(GPIO_RES, GPIO_MODE_OUTPUT);
        gpio_set_direction(GPIO_BUSY, GPIO_MODE_INPUT);
}

static spi_device_handle_t epd_device;

void epd_io_init(void) {
        epd_io_configure_gpio_direction();

        spi_bus_config_t buscfg = {
            .mosi_io_num = GPIO_MOSI,
            .sclk_io_num = GPIO_SCLK,
            .quadhd_io_num = -1,
            .miso_io_num = -1,
            .quadwp_io_num = -1,
            .max_transfer_sz = SPI_MAX_TRANSFER_SIZE,
        };

        ESP_ERROR_CHECK(
            spi_bus_initialize(ESP32S3_HOST, &buscfg, SPI_DMA_CH_AUTO));

        // adding the device
        spi_device_interface_config_t epd_cfg = {
            .clock_speed_hz = UC8253_SPI_CLOCK_HZ,
            .mode = 0,
            .spics_io_num = GPIO_CS,
            .queue_size = 1,
        };

        ESP_ERROR_CHECK(
            spi_bus_add_device(ESP32S3_HOST, &epd_cfg, &epd_device));
}

void epd_io_delay_ms(uint16_t ms) {
        vTaskDelay(pdMS_TO_TICKS(ms));
}

void epd_io_wait_busy(void) {
        for (;;) {
                if (gpio_get_level(GPIO_BUSY) == GPIO_LEVEL_HIGH) {
                        break;
                }
                epd_io_delay_ms(1);
        }
}

void epd_io_reset(void) {
        gpio_set_level(GPIO_RES, GPIO_LEVEL_HIGH);
        epd_io_delay_ms(1);
        gpio_set_level(GPIO_RES, GPIO_LEVEL_LOW);
        epd_io_delay_ms(5);
        gpio_set_level(GPIO_RES, GPIO_LEVEL_HIGH);
        epd_io_delay_ms(1);

        epd_io_wait_busy();
}

void epd_io_cmd(uint8_t cmd) {
        gpio_set_level(GPIO_DC, GPIO_LEVEL_LOW);
        spi_transaction_t cmd_transaction = {
            .length = 8,
            .tx_buffer = &cmd,
        };

        ESP_ERROR_CHECK(
            spi_device_polling_transmit(epd_device, &cmd_transaction));
}

void epd_io_cmd_with_busy_wait(uint8_t cmd) {
        epd_io_cmd(cmd);
        epd_io_delay_ms(10);
        epd_io_wait_busy();
}

void epd_io_data(const uint8_t *fb, uint16_t size) {
        gpio_set_level(GPIO_DC, GPIO_LEVEL_HIGH);

        const uint8_t *chunck_bf = fb;
        while (size > 0) {
                uint16_t data_size = (size < SPI_MAX_TRANSFER_SIZE)
                                         ? size
                                         : SPI_MAX_TRANSFER_SIZE;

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
