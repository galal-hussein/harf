#ifndef HARF_UI_THEME
#define HARF_UI_THEME

#include "fonts.h"

#include <stdint.h>

typedef enum : uint8_t {
        UI_THEME_HARF, // 0
        UI_THEMES_COUNT,
} ui_theme_id;

typedef enum : uint8_t {
        MENU_TABLE_STYLE,
        // TODO: ICONS STYLE, BOXES STYLE
} ui_menu_style;

typedef enum : uint8_t {
        ALIGN_LEFT,
        ALIGN_RIGHT,
        ALIGN_CENTER,
        NO_ALIGN,
} ui_alignment_type;

typedef enum : uint8_t {
        BAR_BUTTON_HINTS,
        RECT_BUTTON_HINTS,
} button_hints_type;

typedef struct _ui_theme ui_theme_t;
typedef struct _ui_header_style_t ui_header_style_t;
typedef struct _ui_footer_style_t ui_footer_style_t;
typedef struct _ui_title_style_t ui_title_style_t;
typedef struct _ui_menu_items_style_t ui_menu_items_style_t;
typedef struct _ui_button_hints_style_t ui_button_hints_style_t;
typedef struct _ui_intro_style_t ui_intro_style_t;
typedef struct _ui_home_style_t ui_home_style_t;
typedef struct _ui_margins ui_margins_t;

struct _ui_margins {
        uint16_t top, bottom, left, right;
};

struct _ui_header_style_t {
        uint16_t line_thickness;
        struct _ui_margins margins;
        const gylph_font_t *font;
        ui_alignment_type battery_alignment;
        ui_alignment_type clock_alignment;
};

struct _ui_footer_style_t {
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

struct _ui_menu_items_style_t {
        uint16_t line_thickness, line_spacing, word_space;
        struct _ui_margins margins;
        const gylph_font_t *font;
        ui_alignment_type alignment;
};

struct _ui_button_hints_style_t {
        button_hints_type type;
        bool rounded, fit_screen, centered;
        uint16_t width, height, word_space;
        struct _ui_margins margins;
        const gylph_font_t *font;
};

struct _ui_intro_style_t {
        ui_footer_style_t footer_style;
        const gylph_font_t *font;
};

struct _ui_home_style_t {
        ui_menu_style menu_style;
        struct _ui_menu_items_style_t menu_items_style;
};

struct _ui_theme {
        ui_intro_style_t intro_style;
        ui_home_style_t home_style;
        ui_header_style_t header_style;
        ui_footer_style_t footer_style;
        ui_title_style_t title_style;
        ui_menu_items_style_t menu_items_style;
        ui_button_hints_style_t button_hints;
};

extern const ui_theme_t *const ui_themes[];

#endif
