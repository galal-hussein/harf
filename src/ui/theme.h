#ifndef HARF_UI_THEME
#define HARF_UI_THEME

#include "fonts.h"

#include <stdint.h>

typedef enum : uint8_t {
        UI_THEME_HARF, // 0
        UI_THEMES_COUNT,
} ui_theme_id;

typedef struct _ui_theme ui_theme_t;
typedef struct _ui_header_style_t ui_header_style_t;
typedef struct _ui_title_style_t ui_title_style_t;
typedef struct _ui_list_style_t ui_list_style_t;
typedef struct _ui_button_hints_style_t ui_button_hints_style_t;

struct _ui_margins {
        uint16_t top, bottom, left, right;
};

struct _ui_header_style_t {
        uint16_t line_thickness;
        struct _ui_margins margins;
        const gylph_font_t *font;
};

struct _ui_title_style_t {
        uint16_t line_spacing;
        struct _ui_margins margins;
        const gylph_font_t *font;
        bool centered;
};

struct _ui_list_style_t {
        uint16_t line_spacing;
        struct _ui_margins margins;
        const gylph_font_t *font;
        bool centered;
};

struct _ui_button_hints_style_t {
        bool rounded, fit_screen, centered;
        uint16_t width, height, space;
        struct _ui_margins margins;
        const gylph_font_t *font;
};

struct _ui_theme {
        struct _ui_header_style_t header_style;
        struct _ui_title_style_t title_style;
        struct _ui_list_style_t list_style;
        struct _ui_button_hints_style_t button_hints;
};

extern const ui_theme_t harf;
extern const ui_theme_t *const ui_themes[];

#endif
