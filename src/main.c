#include "bus.h"
#include "esp_err.h"
#include "freertos/idf_additions.h"
#include "geometry.h"
#include "renderer.h"
#include "uc8253.h"
#include "ui/settings.h"
#include "ui/theme.h"
#include "ui/view.h"

#include <esp_chip_info.h>
#include <esp_flash.h>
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
        ESP_LOGI(LOG_TAG, "starting Harf firmware");

        esp_chip_info_t chip_info;
        uint32_t flash_size;
        esp_chip_info(&chip_info);
        ESP_LOGI(LOG_TAG, "This is %s chip with %d CPU core(s), WiFi%s%s, ",
                 CONFIG_IDF_TARGET, chip_info.cores,
                 (chip_info.features & CHIP_FEATURE_BT) ? "/BT" : "",
                 (chip_info.features & CHIP_FEATURE_BLE) ? "/BLE" : "");

        unsigned major_rev = chip_info.revision / 100;
        unsigned minor_rev = chip_info.revision % 100;
        ESP_LOGI(LOG_TAG, "silicon revision v%d.%d, ", major_rev, minor_rev);
        if (esp_flash_get_size(NULL, &flash_size) != ESP_OK) {
                ESP_LOGI(LOG_TAG, "Get flash size failed");
                return;
        }

        ESP_LOGI(LOG_TAG, "%uMB %s flash\n", flash_size / (1024 * 1024),
                 (chip_info.features & CHIP_FEATURE_EMB_FLASH) ? "embedded"
                                                               : "external");

        ESP_LOGI(LOG_TAG, "Minimum free heap size: %d bytes\n",
                 esp_get_minimum_free_heap_size());

        bus_init(harf_c3);

        renderer_fb_t *fb = malloc(sizeof(renderer_fb_t));

        fb->height = harf_c3.display_height;
        fb->width = harf_c3.display_width;
        fb->buffer_size = harf_c3.display_height * harf_c3.display_width / 8;
        fb->pixels = calloc(fb->buffer_size, sizeof(uint8_t));

        fb->rotation = ROTATION_180;

        renderer_t *renderer = malloc(sizeof(renderer_t));
        renderer->fb = fb;
        renderer->inverted = false;

        //invert_screen(renderer);

        const ui_theme_t *theme = ui_themes[UI_THEME_HARF];

        //const ui_view_t *intro_v = ui_views[UI_VIEW_INTRO];
        //intro_v->event_table.render(intro_v, renderer, theme);

        // const ui_view_t *home_v = ui_views[UI_VIEW_HOME];
        // home_v->event_table.render(home_v, renderer, theme);

        //const ui_view_t *settings_v = ui_views[UI_VIEW_SETTINGS];
        //settings_v->event_table.render(settings_v, renderer, theme);

        const ui_view_t *books_v = ui_views[UI_VIEW_BOOKS];
        books_v->event_table.render(books_v, renderer, theme);

        uc8253_display(FULL_REFRESH, renderer->fb->pixels,
                       renderer->fb->buffer_size, renderer->fb->pixels,
                       renderer->fb->buffer_size);
}
