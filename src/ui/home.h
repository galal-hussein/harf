#ifndef HARF_UI_HOME
#define HARF_UI_HOME

#include "ui/ui.h"
#include "view.h"

#include <stdint.h>

typedef enum : uint8_t {
        BUTTON_HINT_RESUME,
        BUTTON_HINT_SELECT,
        BUTTON_HINT_UP_DOWN,
        BUTTON_HINTS_COUNT,
} button_hint_name;

typedef enum : uint8_t {
        MENU_RESUME_ITEM,
        MENU_BOOKS_ITEM,
        MENU_SETTINGS_ITEM,
        MENU_TRANSFER_ITEM,
        ITEMS_COUNT,
} home_menu_item;

typedef struct {
        const char view_name[256];
        ui_menu_item_t menu[ITEMS_COUNT];
        ui_button_hint_t hints[BUTTON_HINTS_COUNT];
} home_components_t;

typedef struct {
        ui_battery_state_t battery;
        ui_clock_state_t clock;
        home_menu_item selected;
} home_state_t;

extern const ui_view_t home_view;

#endif
