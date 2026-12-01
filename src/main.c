#include "fonts/fonts.h"
#include "renderer/renderer.h"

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

        char hello_world[] =
            "hello world, again my name is hussein galal abdelaziz ahmed "
            "sayed, this "
            "is harf a custom firmware for ESP32-S3 based ereaders designed "
            "specifically for DIY pocket ereader on WeAct studio screens";

        draw_text(renderer, hello_world);

        render_screen(renderer);

        return 0;
}
