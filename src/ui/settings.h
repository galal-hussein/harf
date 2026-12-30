#ifndef HARF_UI_SETTINGS_MAIN
#define HARF_UI_SETTINGS_MAIN

#include "ui/ui.h"
#include "view.h"

#include <stdint.h>

#define SETTINGS_SHOW_BATTERY_NAME "enable battery"
#define SETTINGS_BATTERY_ALIGNMENT_NAME "battery alignment"
#define SETTINGS_SHOW_CLOCK_NAME "show clock"
#define SETTINGS_CLOCK_ALIGNMENT_NAME "clock alignment"
#define SETTINGS_TIMEZONE_NAME "timezone"
#define SETTINGS_THEME_NAME "theme"

typedef enum : uint8_t {
        SETTINGS_BUTTON_HINT_BACK,
        SETTINGS_BUTTON_HINT_SELECT,
        SETTINGS_BUTTON_HINT_UP_DOWN,
        SETTINGS_BUTTON_HINTS_COUNT,
} settings_button_hint_name;

typedef enum : uint8_t {
        SETTINGS_SHOW_BATTERY,
        SETTINGS_BATTERY_ALIGNMENT,
        SETTINGS_SHOW_CLOCK,
        SETTINGS_CLOCK_ALIGNMENT,
        SETTINGS_TIMEZONE,
        SETTINGS_THEME,
        SETTINGS_ITEMS_COUNT,
} settings_menu_item;

typedef struct {
        const char view_name[256];
        ui_settings_item_t settings[SETTINGS_ITEMS_COUNT];
        ui_button_hint_t hints[SETTINGS_BUTTON_HINTS_COUNT];
} settings_components_t;

// the settings must be aligned with the ui items
typedef struct {
        settings_menu_item selected;
        // TODO: This should be different struct from the settings module
        ui_settings_item_t settings[SETTINGS_ITEMS_COUNT];
        ui_overlay_state_t overlay;
} settings_state_t;

extern const ui_view_t settings_view;

#endif
