#ifndef __HARF_FONTS_H
#define __HARF_FONTS_H

#include <stdint.h>

typedef enum : uint8_t {
        FONT_NOTO_SANS_REGULAR_12PT,
        FONT_COUNT,
} gylph_fonts;

typedef struct {
        uint16_t bitmap_offset;
        uint8_t width, height, cursor_advance;
        int8_t bearing_x, bearing_y;
} gylph_metrics_t;

typedef struct {
        const uint8_t *bitmap;
        const gylph_metrics_t *metrics;
        uint16_t start, end;
} gylph_font_t;

extern const gylph_font_t noto_sans_regular_12pt;

#endif
