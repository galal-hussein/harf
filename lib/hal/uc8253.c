#include "uc8253.h"

#include "epd_io.h"

#include <stdint.h>

void uc8253_init() {
        epd_io_reset();

        // panel settings
        epd_io_cmd(0x00);
        uint8_t cmd_data = 0xD7;
        epd_io_data(&cmd_data, 1);
        cmd_data = 0x0E;
        epd_io_data(&cmd_data, 1);

        // CDI
        epd_io_cmd(0x50);
        cmd_data = 0x47;
        epd_io_data(&cmd_data, 1);
}

void uc8253_deep_sleep() {
        epd_io_wait_busy();
        epd_io_cmd(0x07);
        uint8_t cmd_data = 0xA5;
        epd_io_data(&cmd_data, 1);
}

void uc8253_quick_clear_refresh_mode() {
        epd_io_cmd(0xE0);
        uint8_t cmd_data = 0x02;
        epd_io_data(&cmd_data, 1);

        epd_io_cmd(0xE5);
        cmd_data = 0x53;
        epd_io_data(&cmd_data, 1);
}

void uc8253_display_full(uint8_t *fb, uint16_t size) {
        uc8253_init();

        epd_io_cmd(0x13);
        epd_io_wait_busy();

        epd_io_data(fb, size);

        //uc8253_quick_clear_refresh_mode();

        epd_io_cmd_with_busy_wait(0x04);
        epd_io_cmd_with_busy_wait(0x12);
        epd_io_cmd_with_busy_wait(0x02);
}

void uc8253_display_fast(uint8_t *old_fb, uint16_t old_size, uint8_t *fb,
                         uint16_t size) {
        uc8253_init();

        epd_io_cmd(0x50);
        uint8_t cmd_data = 0xC7;
        epd_io_data(&cmd_data, 1);

        epd_io_cmd_with_busy_wait(0x10);
        epd_io_data(old_fb, old_size);

        epd_io_cmd_with_busy_wait(0x13);
        epd_io_data(fb, size);

        epd_io_cmd_with_busy_wait(0x04);

        epd_io_cmd_with_busy_wait(0x12);

        epd_io_cmd_with_busy_wait(0x02);

        epd_io_delay_ms(10);
}
