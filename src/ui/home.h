#ifndef HARF_UI_HOME
#define HARF_UI_HOME

#include "ui.h"
#include "view.h"

#include <stdint.h>

typedef struct {
        const char view_name[256];
        const ui_menu_item_t *const ui_menu_items;
        const uint16_t ui_menu_items_size;
} home_components_t;

typedef struct {
        uint16_t selected_item;
        // TODO: add current book, and progress stats
} home_state_t;

extern const ui_view_t home_view;

#endif
