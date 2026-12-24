#include "home.h"

#include "icons/icons.h"
#include "renderer.h"
#include "ui.h"
#include "ui/theme.h"
#include "ui/view.h"

#include <esp_log.h>
#include <stdint.h>

#define HOME_VIEW_NAME "home"
#define HOME_VIEW_ITEMS_COUNT 4

static constexpr char HARF_LOG_TAG[] = "harf_log_ui_home";

static const ui_menu_item_t home_list_items[HOME_VIEW_ITEMS_COUNT] = {
    {"File Browser", UI_VIEW_FILE_BROWSER},
    {"File Transfer", UI_VIEW_FILE_TRANSFER},
    {"Settings", UI_VIEW_SETTINGS},
    {"Library", UI_VIEW_LIBRARY},
};

static const home_components_t home_components = {
    .view_name = HOME_VIEW_NAME,
    .ui_menu_items = home_list_items,
    .ui_menu_items_size = HOME_VIEW_ITEMS_COUNT,
};

static home_state_t home_state = {
    .selected_item = 0,
};

static void on_enter(ui_view_t *view, renderer_t *renderer) {}

static void render(const ui_view_t *view, renderer_t *renderer,
                   const ui_theme_t *theme) {
        if (renderer == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "failed to render, renderer is null");
                return;
        }

        if (view == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "failed to render, view is null");
                return;
        }

        if (theme == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "failed to render, theme is null");
                return;
        }

        uint16_t x = 0, y = 0;

        y = ui_render_header(renderer, theme->header_style, x, y);

        y = ui_render_footer(renderer, theme->footer_style, x, y);

        y = (get_display_height(renderer) / 2) - 50;
        x = 20;

        draw_bmp(renderer, icons[LOGO_LONG_204x84], x, y, 204, 84);

        // displaying the home view along with the current state
        //if (theme->home_style.menu_style == MENU_TABLE_STYLE) {
        //        home_components_t *home_components =
        //            (home_components_t *)view->components;
        //        if (home_components == nullptr) {
        //                return;
        //        }

        //        y = ui_render_menu(renderer, theme->home_style.menu_items_style,
        //                           home_components->ui_menu_items,
        //                           home_components->ui_menu_items_size, x, y);
        //}
}

static const ui_view_event_t home_event_table = {
    .on_enter = on_enter,
    .render = render,
};

const ui_view_t home_view = {
    .components = &home_components,
    .state = &home_state,
    .event_table = home_event_table,
};
