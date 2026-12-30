#include "renderer.h"

#include "fonts.h"

#include <esp_log.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static constexpr char HARF_LOG_TAG[] = "harf_log_renderer";

void fb_set_pixel(renderer_fb_t *fb, bool inverted, uint16_t x, uint16_t y) {
        if (fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "Framebuffer is nil");
                return;
        }

        uint16_t rx, ry;
        switch (fb->rotation) {
                case ROTATION_0:
                        rx = fb->width - 1 - x;
                        ry = y;
                        break;
                case ROTATION_90:
                        rx = fb->width - 1 - y;
                        ry = fb->height - 1 - x;
                        break;
                case ROTATION_180:
                        rx = x;
                        ry = fb->height - 1 - y;
                        break;
                case ROTATION_270:
                        rx = y;
                        ry = x;
                        break;
                default:
                        return;
        }

        if (rx >= fb->width || ry >= fb->height) {
                ESP_LOGE(HARF_LOG_TAG,
                         "(%ul) coordinates are out of bounds of framebuffer");
                return;
        }

        uint16_t byte_index = (ry * fb->width / 8) + (rx / 8);
        uint8_t bit_index = 7 - (rx % 8);

        if (inverted) {
                fb->pixels[byte_index] &= ~(1 << bit_index);
        } else {

                fb->pixels[byte_index] |= 1 << bit_index;
        }
}

static void draw_gylph(renderer_t *renderer, uint16_t x, uint16_t y,
                       gylph_metrics_t m, const uint8_t *bitmap) {
        if (renderer == nullptr || renderer->fb == nullptr ||
            bitmap == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "Framebuffer, or Bitmap is nil");
                return;
        }

        int bbox_x = x + m.bearing_x;
        int bbox_y = y + m.bearing_y;

        for (uint8_t row = 0; row < m.height; row++) {
                for (uint8_t col = 0; col < m.width; col++) {
                        uint16_t bit_index = (row * m.width) + col;
                        if (bitmap[m.bitmap_offset + (bit_index / 8)] &
                            (0x80 >> bit_index % 8)) {
                                fb_set_pixel(renderer->fb, renderer->inverted,
                                             bbox_x + col, bbox_y + row);
                        }
                }
        }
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

uint16_t text_width(char const *text, const gylph_font_t *font) {
        uint16_t width = 0;
        const char *iter = text;
        while (*iter != '\0') {
                width += font->metrics[*iter - font->start].advance_x;
                iter++;
        }
        return width;
}

void draw_bmp(renderer_t *renderer, const uint8_t *bmp, uint16_t x, uint16_t y,
              uint8_t w, uint8_t h) {
        for (uint8_t row = 0; row < h; row++) {
                uint16_t n_x = x;
                for (uint8_t col = 0; col < w; col++) {
                        uint16_t byte_index = (row * ((w + 7) / 8)) + (col / 8);
                        uint16_t bit_index = col % 8;
                        if ((bmp[byte_index] & (0x80 >> bit_index % 8)) == 0) {
                                fb_set_pixel(renderer->fb, renderer->inverted,
                                             n_x, y);
                        }
                        n_x++;
                }
                y++;
        }
}

void draw_text(renderer_t *renderer, uint16_t x, uint16_t y, char const *text,
               const gylph_font_t *font) {

        uint16_t cursor_x = x;
        if (renderer == nullptr || renderer->fb == nullptr || font == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "Renderer, Framebuffer, or Font is nil");
                return;
        }

        // TODO: Add focus reading as an option to the text renderer
        // TODO: check markup language for bold/italic/bold_italic or focus reading
        while (*text != '\0') {
                uint16_t gylph_m_index = *text - font->start;
                draw_gylph(renderer, cursor_x, y, font->metrics[gylph_m_index],
                           font->bitmap);
                cursor_x += font->metrics[gylph_m_index].advance_x;

                // wrapping
                if (*text == SPACE_CHAR_CODE) {
                        if (cursor_x + word_width(text, font) >
                            get_display_width(renderer)) {
                                // reset the pen x to the start cursor
                                // and increase the pen y with advance y
                                cursor_x = x;
                                y += font->advance_y;
                        }
                }

                ++text;
        }
}

void draw_ntext(renderer_t *renderer, uint16_t x, uint16_t y, char const *text,
                const gylph_font_t *font, uint16_t size) {
        if (renderer == nullptr || renderer->fb == nullptr || font == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "Renderer, Framebuffer, or Font is nil");
                return;
        }

        ESP_LOGD(HARF_LOG_TAG, "drawing text with size %d", size);

        // create new text and send it to the draw_text function
        char buf[size + 1];
        strncpy(buf, text, size);

        draw_text(renderer, x, y, buf, font);
}

void render_screen(renderer_t *renderer) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "Renderer or Framebuffer is nil");
                return;
        }

        FILE *fptr;

        // Open a file in writing mode
        fptr = fopen("ereader.pbm", "wb");
        if (fptr == nullptr) {
                return;
        }

        fprintf(fptr, "P4\n240 416\n");
        for (size_t i = 0; i < renderer->fb->height * renderer->fb->width / 8;
             i++) {
                fwrite(&renderer->fb->pixels[i], 1, 1, fptr);
        }

        // Close the file
        fclose(fptr);
}

void clear_buffer(renderer_t *renderer) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "Renderer or Framebuffer is nil");
                return;
        }

        // TODO: Add the inverted screen (Night mode) bit.
        memset(renderer->fb->pixels, 0x00, renderer->fb->buffer_size);
}

void renderer_free(renderer_t *renderer) {
        if (renderer == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "Renderer is nil");
                return;
        }

        if (renderer->fb != nullptr) {
                free(renderer->fb->pixels);
                free(renderer->fb);
        }

        free(renderer);
}

uint16_t get_display_width(renderer_t *renderer) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "Renderer or Framebuffer is nil");
                return 0;
        }
        if (renderer->fb->rotation == ROTATION_0 ||
            renderer->fb->rotation == ROTATION_180) {
                return renderer->fb->width;
        }
        return renderer->fb->height;
}

uint16_t get_display_height(renderer_t *renderer) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "Renderer or Framebuffer is nil");
                return 0;
        }
        if (renderer->fb->rotation == ROTATION_0 ||
            renderer->fb->rotation == ROTATION_180) {
                return renderer->fb->height;
        }
        return renderer->fb->width;
}

void invert_screen(renderer_t *renderer) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "Renderer or Framebuffer is nil");
                return;
        }

        for (size_t i = 0; i < renderer->fb->height * renderer->fb->width / 8;
             i++) {
                renderer->fb->pixels[i] = ~renderer->fb->pixels[i];
        }
}

fb_screen_rotation get_display_orientation(renderer_t *renderer) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "Renderer or Framebuffer is nil");
                return ROTATION_0;
        }

        return renderer->fb->rotation;
}
