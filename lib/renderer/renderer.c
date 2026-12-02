#include "renderer.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MIN(a, b)                                                              \
        ({                                                                     \
                __typeof__(a) _a = (a);                                        \
                __typeof__(b) _b = (b);                                        \
                _a < _b ? _a : _b;                                             \
        })

static void fb_set_pixel(renderer_fb_t *fb, uint16_t x, uint16_t y) {
        if (fb == NULL) {
                return;
        }

        uint16_t rx, ry;
        switch (fb->rotation) {
                case ROTATION_0:
                        rx = x;
                        ry = y;
                        break;
                case ROTATION_90:
                        rx = fb->width - 1 - y;
                        ry = x;
                        break;
                case ROTATION_180:
                        rx = fb->width - 1 - x;
                        ry = fb->height - 1 - y;
                        break;
                case ROTATION_270:
                        rx = y;
                        ry = fb->height - 1 - x;
        }

        if (rx >= fb->width || ry >= fb->height) {
                return;
        }

        uint8_t mask = 0x80 >> (rx % 8);
        fb->pixels[(ry * fb->width / 8) + (rx / 8)] |= mask;
}

static void draw_gylph(renderer_fb_t *fb, renderer_cursor_t *pen,
                       gylph_metrics_t m, const uint8_t *bitmap) {
        if (fb == NULL || pen == NULL || bitmap == NULL) {
                return;
        }

        int bbox_x = pen->x + m.bearing_x;
        int bbox_y = pen->y + m.bearing_y;

        for (uint8_t row = 0; row < m.height; row++) {
                for (uint8_t col = 0; col < m.width; col++) {
                        uint16_t bit_index = (row * m.width) + col;
                        if (bitmap[m.bitmap_offset + (bit_index / 8)] &
                            (0x80 >> bit_index % 8)) {
                                fb_set_pixel(fb, bbox_x + col, bbox_y + row);
                        }
                }
        }

        // advance the pen position
        pen->x += m.advance_x;
}

static uint16_t word_width(char const *text, const gylph_font_t *font) {
        uint16_t width = 0;
        const char *iter = text + 1;
        while (*iter != SPACE_CHAR_CODE && *iter != '\0') {
                width += font->metrics[*iter - font->start].width;
                iter++;
        }
        return width;
}

static void wrap_buffer(renderer_t *renderer, const char *text,
                        const gylph_font_t *font) {
        uint8_t rotation = renderer->fb->rotation;
        uint16_t screen_limit = renderer->fb->width;

        if (rotation == ROTATION_90 || rotation == ROTATION_270) {
                screen_limit = renderer->fb->height;
        }

        if (renderer->cursor->x + word_width(text, font) > screen_limit) {
                // reset the pen x to the start cursor
                // and increase the pen y with advance y
                renderer->cursor->x = 10;
                renderer->cursor->y += font->advance_y;
        }
}

void draw_text(renderer_t *renderer, char const *text) {
        if (renderer == NULL || renderer->fb == NULL ||
            renderer->cursor == NULL || renderer->active_font == NULL) {
                return;
        }

        // TODO: Add focus reading as an option to the text renderer
        uint8_t focus_reading = 0;
        // TODO: check markup language for bold/italic/bold_italic or focus reading
        while (*text != '\0') {
                // default to regular
                const gylph_font_t *selected_font =
                    renderer->active_font->regular;

                if (focus_reading < 2) {
                        selected_font = renderer->active_font->bold;
                        ++focus_reading;
                }

                uint16_t gylph_m_index = *text - selected_font->start;
                draw_gylph(renderer->fb, renderer->cursor,
                           selected_font->metrics[gylph_m_index],
                           selected_font->bitmap);

                // wrapping
                if (*text == SPACE_CHAR_CODE) {
                        focus_reading = 0;
                        wrap_buffer(renderer, text, selected_font);
                }

                ++text;
        }
}

//TODO : consider Bresenham's algorithm for drawing slopped lines.
void draw_line(renderer_t *renderer, uint16_t x0, uint16_t y0, uint16_t x1,
               uint16_t y1) {
        if (renderer == NULL || renderer->fb == NULL) {
                return;
        }

        uint16_t width = renderer->fb->width;
        uint16_t height = renderer->fb->height;

        if (x0 == x1) {
                // horizontal lines
                if (y1 < y0) {
                        uint16_t tmp = y1;
                        y1 = y0;
                        y0 = tmp;
                };
                uint16_t y_limit = MIN(y1, height);
                for (uint16_t i = y0; i <= y_limit; i++) {
                        fb_set_pixel(renderer->fb, x0, i);
                }
        } else if (y0 == y1) {
                // vertical lines
                if (x1 < x0) {
                        uint16_t tmp = x1;
                        x1 = x0;
                        x0 = tmp;
                }
                uint16_t x_limit = MIN(x1, width);
                for (uint16_t i = x0; i <= x_limit; i++) {
                        fb_set_pixel(renderer->fb, i, y0);
                }
        } else {
                // not supported
                return;
        }
}

void render_screen(renderer_t *renderer) {
        if (renderer == NULL || renderer->fb == NULL) {
                return;
        }

        FILE *fptr;

        // Open a file in writing mode
        fptr = fopen("ereader.pbm", "wb");
        if (fptr == NULL) {
                return;
        }

        fprintf(fptr, "P4\n416 240\n");
        for (size_t i = 0; i < renderer->fb->height * renderer->fb->width;
             i++) {
                fwrite(&renderer->fb->pixels[i], 1, 1, fptr);
        }

        // Close the file
        fclose(fptr);
}

void renderer_free(renderer_t *renderer) {
        if (renderer == NULL) {
                return;
        }
        if (renderer->fb != NULL) {
                free(renderer->fb->pixels);
                free(renderer->fb);
        }
        free(renderer->active_font);
        free(renderer->cursor);
        free(renderer);
}
