#ifndef HARF_UI
#define HARF_UI

#include "icons.h"
#include "renderer.h"
#include "ui/theme.h"
#include "ui/view.h"

#include <stdint.h>
#include <time.h>

/** 
 * @file ui.h
 * @brief a basic module to define and render different components.
 */

#define BUTTON_HINT_RESUME_NAME "Resume"
#define BUTTON_HINT_BACK_NAME "Back"
#define BUTTON_HINT_SELECT_NAME "Select"
#define BUTTON_HINT_UP_NAME "Up"
#define BUTTON_HINT_DOWN_NAME "Down"
#define BUTTON_HINT_UP_DOWN_NAME "U/D"

typedef struct _ui_button_hint ui_button_hint_t;
typedef struct _ui_menu_item ui_menu_item_t;
typedef struct _ui_logo ui_logo_t;
typedef struct _ui_battery_state ui_battery_state_t;
typedef struct _ui_clock_state ui_clock_state_t;

struct _ui_clock_state {
        time_t t;
        ui_alignment_type alignment;
};

struct _ui_battery_state {
        int8_t percentage;
        ui_alignment_type alignment;
};

struct _ui_button_hint {
        char name[32];
        icon_name icon_name;
        uint16_t icon_width, icon_height;
};

struct _ui_menu_item {
        char name[64];
        const ui_view_id target;
        const icon_name icon_name;
        uint16_t icon_width, icon_height;
};

struct _ui_logo {
        icon_name name;
        uint16_t width, height;
};

uint16_t ui_render_header(renderer_t *renderer, ui_header_style_t header,
                          ui_clock_state_t clock, ui_battery_state_t battery);

uint16_t ui_render_footer(renderer_t *renderer, ui_footer_style_t footer,
                          ui_clock_state_t clock, ui_battery_state_t battery);

uint16_t ui_render_page_title(renderer_t *renderer, ui_title_style_t title,
                              const char *title_text, uint16_t x, uint16_t y);

void ui_render_button_hints(renderer_t *renderer,
                            ui_button_hints_style_t hints_style,
                            const ui_button_hint_t *hints, uint8_t hints_size,
                            uint16_t x, uint16_t y);

uint16_t ui_render_menu(renderer_t *renderer, ui_menu_items_style_t list_style,
                        const ui_menu_item_t *list, uint16_t list_size,
                        uint8_t selected, uint16_t x, uint16_t y);

uint16_t ui_render_logo(renderer_t *renderer, uint16_t x, uint16_t y,
                        ui_logo_t logo);
#endif
