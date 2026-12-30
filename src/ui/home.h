#ifndef HARF_UI_HOME
#define HARF_UI_HOME

#include "ui/ui.h"
#include "view.h"

#include <stdint.h>

typedef enum : uint8_t {
        HOME_BUTTON_HINT_RESUME,
        HOME_BUTTON_HINT_SELECT,
        HOME_BUTTON_HINT_UP_DOWN,
        HOME_BUTTON_HINTS_COUNT,
} home_button_hint_name;

typedef enum : uint8_t {
        MENU_RESUME_ITEM,
        MENU_BOOKS_ITEM,
        MENU_SETTINGS_ITEM,
        MENU_TRANSFER_ITEM,
        HOME_ITEMS_COUNT,
} home_menu_item;

typedef struct {
        const char view_name[256];
        ui_menu_item_t menu[HOME_ITEMS_COUNT];
        ui_button_hint_t hints[HOME_BUTTON_HINTS_COUNT];
} home_components_t;

typedef struct {
        home_menu_item selected;
        ui_overlay_state_t overlay;
        ui_read_progress_t read_progress;
} home_state_t;

extern const ui_view_t home_view;

#endif
