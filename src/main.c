#include "fonts.h"
#include "renderer.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define WEACT_3_7_EPAPER_MODULE_WIDTH 416
#define WEACT_3_7_EPAPER_MODULE_HEIGHT 240

int main() {
        renderer_cursor_t *pen = malloc(sizeof(renderer_cursor_t));
        pen->x = 10;
        pen->y = 24;

        renderer_fb_t *fb = malloc(sizeof(renderer_fb_t));
        fb->pixels = calloc(WEACT_3_7_EPAPER_MODULE_WIDTH / 8 *
                                WEACT_3_7_EPAPER_MODULE_HEIGHT,
                            sizeof(uint8_t));
        fb->height = WEACT_3_7_EPAPER_MODULE_HEIGHT;
        fb->width = WEACT_3_7_EPAPER_MODULE_WIDTH;
        fb->rotation = ROTATION_0;

        renderer_t *renderer = malloc(sizeof(renderer_t));
        renderer->fb = fb;
        renderer->cursor = pen;
        renderer->active_font = &noto_sans_12pt;

        char hello_world[] = "This is Harf. A custom firmware for DIY ereaders "
                             "based on esp32-s3 and esp32-c3";

        draw_text(renderer, hello_world);

        render_screen(renderer);

        renderer_free(renderer);

        return 0;
}
