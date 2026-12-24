#ifndef HARF_UI
#define HARF_UI

#include "renderer.h"
#include "ui/theme.h"

#include <stdint.h>

/** 
 * @file ui.h
 * @brief a basic module to define and render different components.
 */

typedef struct _ui_menu_item ui_menu_item_t;

struct _ui_menu_item {
        const char *name;
        const uint16_t target;
};

uint16_t ui_render_header(renderer_t *renderer, ui_header_style_t header,
                          uint16_t x, uint16_t y);

uint16_t ui_render_footer(renderer_t *renderer, ui_footer_style_t footer,
                          uint16_t x, uint16_t y);

uint16_t ui_render_page_title(renderer_t *renderer, ui_title_style_t title,
                              const char *title_text, uint16_t x, uint16_t y);

void ui_render_button_hints(renderer_t *renderer,
                            ui_button_hints_style_t buttons, uint16_t x,
                            uint16_t y);

uint16_t ui_render_menu(renderer_t *renderer, ui_menu_items_style_t list,
                        const ui_menu_item_t *ui_items, uint16_t ui_items_size,
                        uint16_t x, uint16_t y);
#endif
