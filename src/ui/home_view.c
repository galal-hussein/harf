#include "view.h"

#define HOME_VIEW_NAME "home"
#define HOME_VIEW_ITEMS_COUNT 4

static const ui_item_t home_list_items[HOME_VIEW_ITEMS_COUNT] = {
    {"file browser", UI_VIEW_FILE_BROWSER},
    {"file transfer", UI_VIEW_FILE_TRANSFER},
    {"settings", UI_VIEW_SETTINGS},
    {"library", UI_VIEW_LIBRARY},
};

const ui_view_t home_view = {
    .name = HOME_VIEW_NAME,
    .ui_items = home_list_items,
    .ui_items_size = HOME_VIEW_ITEMS_COUNT,
    .header_enabled = true,
    .title_enabled = true,
    .button_hints_enabled = true,
};
