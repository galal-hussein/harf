#include "epd_io.h"
#include "fonts.h"
#include "geometry.h"
#include "renderer.h"
#include "uc8253.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define WEACT_3_7_EPAPER_MODULE_WIDTH 240
#define WEACT_3_7_EPAPER_MODULE_HEIGHT 416

void app_main(void) {
        epd_io_init();

        renderer_cursor_t *pen = malloc(sizeof(renderer_cursor_t));
        pen->x = 10;
        pen->y = 24;

        renderer_fb_t *fb = malloc(sizeof(renderer_fb_t));
        uint16_t fb_size =
            WEACT_3_7_EPAPER_MODULE_HEIGHT * WEACT_3_7_EPAPER_MODULE_WIDTH / 8;
        fb->pixels = calloc(fb_size, sizeof(uint8_t));

        fb->height = WEACT_3_7_EPAPER_MODULE_HEIGHT;
        fb->width = WEACT_3_7_EPAPER_MODULE_WIDTH;
        fb->rotation = ROTATION_180;

        renderer_t *renderer = malloc(sizeof(renderer_t));
        renderer->fb = fb;
        renderer->cursor = pen;
        renderer->active_font = &noto_sans_12pt;

        char hello_world[] = "This is Harf. A custom firmware for DIY ereaders "
                             "based on esp32-s3 and esp32-c3";
        draw_text(renderer, hello_world);

        uc8253_display_full(renderer->fb->pixels, fb_size);
}

//int main() {
//        renderer_cursor_t *pen = malloc(sizeof(renderer_cursor_t));
//        pen->x = 10;
//        pen->y = 24;
//
//        renderer_fb_t *fb = malloc(sizeof(renderer_fb_t));
//        fb->pixels = calloc(WEACT_3_7_EPAPER_MODULE_WIDTH / 8 *
//                                WEACT_3_7_EPAPER_MODULE_HEIGHT,
//                            sizeof(uint8_t));
//        fb->height = WEACT_3_7_EPAPER_MODULE_HEIGHT;
//        fb->width = WEACT_3_7_EPAPER_MODULE_WIDTH;
//
//        renderer_t *renderer = malloc(sizeof(renderer_t));
//        renderer->fb = fb;
//        renderer->cursor = pen;
//        renderer->active_font = &noto_sans_12pt;
//
//        char hello_world[] = "This is Harf. A custom firmware for DIY ereaders "
//                             "based on esp32-s3 and esp32-c3";
//
//        draw_text(renderer, hello_world);
//
//        draw_line(renderer, 0, 209, 250, 209);
//
//        render_screen(renderer);
//
//        return 0;
//}
