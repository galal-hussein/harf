#include "fonts.h"

#include <render.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void fb_set_pixel(render_fb_t *fb, uint16_t x, uint16_t y) {
        if (fb == NULL) {
                return;
        }

        if (x < 0 || x >= fb->width || y < 0 || y >= fb->height) {
                return;
        }

        uint8_t mask = 0x80 >> (x % 8);
        fb->pixels[(y * fb->width / 8) + (x / 8)] |= mask;
}

void fb_clear(render_fb_t *fb) {
        if (fb == NULL) {
                return;
        }

        memset(fb, 0, fb->width * fb->height);
}

void draw_gylph(render_fb_t *fb, render_cursor_t *pen, gylph_metrics_t m,
                const uint8_t *bitmap) {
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
        pen->x += m.cursor_advance;
}

void draw_text(render_fb_t *fb, char const *text, render_cursor_t *pen,
               const gylph_font_t *font) {
        if (fb == NULL || pen == NULL || font == NULL) {
                return;
        }

        while (*text != '\0') {
                // get the gylph from the bitmap
                uint16_t gylph_m_index = *text - font->start;
                draw_gylph(fb, pen, font->metrics[gylph_m_index], font->bitmap);
                ++text;
        }
}

// placeholder
void render_screen(render_fb_t *fb) {
        if (fb == NULL) {
                return;
        }

        FILE *fptr;

        // Open a file in writing mode
        fptr = fopen("ereader.pbm", "wb");
        if (fptr == NULL) {
                return;
        }

        fprintf(fptr, "P4\n416 240\n");
        for (size_t i = 0; i < fb->height * fb->width; i++) {
                fwrite(&fb->pixels[i], 1, 1, fptr);
        }

        // Close the file
        fclose(fptr);
}

void fb_free(render_fb_t *fb) {
        if (fb == NULL) {
                return;
        }
        free(fb->pixels);
        free(fb);
}
