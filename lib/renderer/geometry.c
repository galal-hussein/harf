#include "geometry.h"

#include "renderer.h"

#include <esp_log.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static constexpr char HARF_LOG_TAG[] = "harf_log_geomtry";

//TODO : consider Bresenham's or midpoint algorithm for drawing slopped lines.
void draw_line(renderer_t *renderer, uint16_t x0, uint16_t y0, uint16_t x1,
               uint16_t y1) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "renderer or framebuffer is nil");
                return;
        }

        if (x0 == x1) {
                if (y1 < y0) {
                        uint16_t tmp = y1;
                        y1 = y0;
                        y0 = tmp;
                };
                uint16_t y_limit = G_MIN(y1, get_display_height(renderer) - 1);
                ESP_LOGV(HARF_LOG_TAG,
                         "drawing vline from y0 (%" PRIu16 ") to y1 (%" PRIu16
                         ") at x (%" PRIu16 ")",
                         y0, y_limit, x0);
                for (uint16_t i = y0; i <= y_limit; i++) {
                        fb_set_pixel(renderer->fb, renderer->inverted, x0, i);
                }
        } else if (y0 == y1) {
                if (x1 < x0) {
                        uint16_t tmp = x1;
                        x1 = x0;
                        x0 = tmp;
                }
                uint16_t x_limit = G_MIN(x1, get_display_width(renderer) - 1);
                ESP_LOGV(HARF_LOG_TAG,
                         "drawing hline from x0 (%" PRIu16 ") to x1 (%" PRIu16
                         ") at y (%" PRIu16 ")",
                         x0, x_limit, y0);
                for (uint16_t i = x0; i <= x_limit; i++) {
                        fb_set_pixel(renderer->fb, renderer->inverted, i, y0);
                }
        } else {
                ESP_LOGV(HARF_LOG_TAG, "only vlines and hlines are supported");
                return;
        }
}

void draw_circle(renderer_t *renderer, uint16_t cx, uint16_t cy, int16_t r,
                 uint8_t cornername) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "renderer or framebuffer is nil");
                return;
        }

        ESP_LOGV(HARF_LOG_TAG,
                 "Drawing circle corner %" PRIu8 " with center (%" PRIu16
                 ",%" PRIu16 ") with radius (%" PRIu16 ")",
                 cornername, cx, cy, r);
        int16_t f = 1 - r;
        int16_t ddF_x = 1;
        int16_t ddF_y = -2 * r;
        int16_t x = 0, y = r;

        while (x < y) {
                if (f >= 0) {
                        y--;
                        ddF_y += 2;
                        f += ddF_y;
                }
                x++;
                ddF_x += 2;
                f += ddF_x;
                if (cornername & BOTTOM_RIGHT_ARC) {
                        fb_set_pixel(renderer->fb, renderer->inverted, cx + x,
                                     cy + y);
                        fb_set_pixel(renderer->fb, renderer->inverted, cx + y,
                                     cy + x);
                }
                if (cornername & TOP_RIGHT_ARC) {
                        fb_set_pixel(renderer->fb, renderer->inverted, cx + x,
                                     cy - y);
                        fb_set_pixel(renderer->fb, renderer->inverted, cx + y,
                                     cy - x);
                }
                if (cornername & BOTTOM_LEFT_ARC) {
                        fb_set_pixel(renderer->fb, renderer->inverted, cx - y,
                                     cy + x);
                        fb_set_pixel(renderer->fb, renderer->inverted, cx - x,
                                     cy + y);
                }
                if (cornername & TOP_LEFT_ARC) {
                        fb_set_pixel(renderer->fb, renderer->inverted, cx - y,
                                     cy - x);
                        fb_set_pixel(renderer->fb, renderer->inverted, cx - x,
                                     cy - y);
                }
        }
}

void draw_rectangle(renderer_t *renderer, uint16_t x, uint16_t y, uint16_t l,
                    uint16_t h) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "renderer or framebuffer is nil");
                return;
        }

        ESP_LOGV(HARF_LOG_TAG,
                 "Drawing rectangle at (%" PRIu16 ",%" PRIu16
                 ") with length (%" PRIu16 ") and width (%" PRIu16 ")",
                 x, y, l, h);

        if (x + l > get_display_width(renderer) - 1 ||
            y + h > get_display_height(renderer) - 1) {
                printf("out of bounds\n");
                // out of bounds
                ESP_LOGE(HARF_LOG_TAG, "rectangle is out of bounds");
                return;
        }

        draw_line(renderer, x, y, x + l, y);
        draw_line(renderer, x, y, x, y + h);
        draw_line(renderer, x + l, y, x + l, y + h);
        draw_line(renderer, x, y + h, x + l, y + h);
}

void draw_round_rectangle(renderer_t *renderer, uint16_t x, uint16_t y,
                          uint16_t l, uint16_t h, uint16_t r) {
        uint16_t max_radius = ((l < h) ? l : h) / 2;
        if (r > max_radius) {
                r = max_radius;
        }

        if (renderer == nullptr || renderer->fb == nullptr) {
                return;
        }

        if (x + l > get_display_width(renderer) - 1 ||
            y + h > get_display_height(renderer) - 1) {
                ESP_LOGE(HARF_LOG_TAG, "rectangle is out of bounds");
                return;
        }

        ESP_LOGV(HARF_LOG_TAG,
                 "Drawing round rectangle at (%" PRIu16 ",%" PRIu16
                 ") with length (%" PRIu16 ") and width (%" PRIu16 ")",
                 x, y, l, h);

        // draw edges
        draw_line(renderer, x + r, y, x + l - r, y);         // top
        draw_line(renderer, x, y + r, x, y + h - r);         // left
        draw_line(renderer, x + r, y + h, x + l - r, y + h); // bottom
        draw_line(renderer, x + l, y + r, x + l, y + h - r); // right

        // draw arcs
        draw_circle(renderer, x + r, y + r, r, TOP_LEFT_ARC);
        draw_circle(renderer, x + l - r, y + r, r, TOP_RIGHT_ARC);
        draw_circle(renderer, x + l - r, y + h - r, r, BOTTOM_RIGHT_ARC);
        draw_circle(renderer, x + r, y + h - r, r, BOTTOM_LEFT_ARC);
}

void draw_filled_rectangle(renderer_t *renderer, uint16_t x, uint16_t y,
                           uint16_t l, uint16_t h) {
        ESP_LOGV(HARF_LOG_TAG,
                 "Drawing filled rectangle at (%" PRIu16 ",%" PRIu16
                 ") with length (%" PRIu16 ") and width (%" PRIu16 ")",
                 x, y, l, h);

        draw_rectangle(renderer, x, y, l, h);
        uint16_t px = x + 1, py = y + 1;
        while (py < y + h) {
                draw_line(renderer, px, py, px + l - 2, py);
                py++;
        }
}
