#include "bus.h"
#include "esp_err.h"
#include "fonts.h"
#include "freertos/idf_additions.h"
#include "geometry.h"
#include "renderer.h"
#include "uc8253.h"

#include <esp_log.h>
#include <esp_timer.h>
#include <nvs_flash.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

static const char *LOG_TAG = "harf_firmware";

static uint32_t now_ms() {
        return (uint32_t)(esp_timer_get_time() / 1000);
}

void app_main(void) {
        esp_err_t ret = nvs_flash_init();
        ESP_ERROR_CHECK(ret);
        vTaskDelay(pdMS_TO_TICKS(2000));
        ESP_LOGI(LOG_TAG, "starting the firmware");

        bus_init(harf_c3);

        // renderer init
        renderer_cursor_t *pen = malloc(sizeof(renderer_cursor_t));
        pen->x = 10;
        pen->y = 24;

        renderer_fb_t *fb = malloc(sizeof(renderer_fb_t));

        fb->height = harf_c3.display_height;
        fb->width = harf_c3.display_width;
        fb->buffer_size = harf_c3.display_height * harf_c3.display_width / 8;
        fb->pixels = calloc(fb->buffer_size, sizeof(uint8_t));

        fb->rotation = ROTATION_180;

        renderer_t *renderer = malloc(sizeof(renderer_t));
        renderer->fb = fb;
        renderer->cursor = pen;
        renderer->active_font = &noto_sans_12pt;

        // testing text
        uint32_t start_ms = now_ms();
        uint8_t *prev = renderer->fb->pixels;
        // hello world
        char hello_world[245] = "HELLO WORLD";
        draw_text(renderer, hello_world);
        uc8253_display_full(renderer->fb->pixels, renderer->fb->buffer_size);

        // fast render
        for (size_t i = 0; i <= 10; i++) {
                fb->pixels = calloc(fb->buffer_size, sizeof(uint8_t));
                renderer->cursor->x = 10;
                renderer->cursor->y = 24 * (i + 1);
                char test_phrase[] = "TESTING FAST RENDERING";
                draw_text(renderer, test_phrase);
                uc8253_display_fast(prev, renderer->fb->buffer_size,
                                    renderer->fb->pixels,
                                    renderer->fb->buffer_size);
                prev = renderer->fb->pixels;
        }

        // testing shapes
        for (size_t i = 0; i <= 10; i++) {
                fb->pixels = calloc(fb->buffer_size, sizeof(uint8_t));
                draw_rectangle(renderer, 50, i * 10 + 50, 30, 30);
                draw_rectangle(renderer, 120, i * 10 + 50, 30, 30);
                draw_rectangle(renderer, 190, i * 10 + 50, 30, 30);
                draw_line(renderer, 0, 200, 240, 200);
                draw_line(renderer, 0, 201, 240, 201);
                uc8253_display_fast(prev, renderer->fb->buffer_size,
                                    renderer->fb->pixels,
                                    renderer->fb->buffer_size);
                prev = renderer->fb->pixels;
        }
}

/*
 *void app_main(void)
{
    printf("Hello world!\n");

    esp_chip_info_t chip_info;
    uint32_t flash_size;
    esp_chip_info(&chip_info);
    printf("This is %s chip with %d CPU core(s), WiFi%s%s, ",
           CONFIG_IDF_TARGET,
           chip_info.cores,
           (chip_info.features & CHIP_FEATURE_BT) ? "/BT" : "",
           (chip_info.features & CHIP_FEATURE_BLE) ? "/BLE" : "");

    unsigned major_rev = chip_info.revision / 100;
    unsigned minor_rev = chip_info.revision % 100;
    printf("silicon revision v%d.%d, ", major_rev, minor_rev);
    if(esp_flash_get_size(NULL, &flash_size) != ESP_OK) {
        printf("Get flash size failed");
        return;
    }

    printf("%uMB %s flash\n", flash_size / (1024 * 1024),
           (chip_info.features & CHIP_FEATURE_EMB_FLASH) ? "embedded" : "external");

    printf("Minimum free heap size: %d bytes\n", esp_get_minimum_free_heap_size());

    for (int i = 10; i >= 0; i--) {
        printf("Restarting in %d seconds...\n", i);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
    printf("Restarting now.\n");
    fflush(stdout);
    esp_restart();
}*/
