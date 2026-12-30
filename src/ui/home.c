#include "home.h"

#include "icons.h"
#include "renderer.h"
#include "ui.h"
#include "ui/theme.h"
#include "ui/view.h"

#include <esp_log.h>
#include <string.h>

#define HOME_VIEW_NAME "home"

static constexpr char HARF_LOG_TAG[] = "harf_log_ui_home";

static const home_components_t home_components = {
    .view_name = HOME_VIEW_NAME,
    .menu =
        {
            [MENU_RESUME_ITEM] =
                {
                    .name = "Resume Reading",
                    .target = UI_VIEW_READER,
                    .icon_name = READ_ICON_17x16,
                    .icon_width = 17,
                    .icon_height = 16,
                },
            [MENU_BOOKS_ITEM] =
                {
                    .name = "Books",
                    .target = UI_VIEW_BOOKS,
                    .icon_name = BOOK_ICON_15x16,
                    .icon_width = 15,
                    .icon_height = 16,
                },
            [MENU_SETTINGS_ITEM] =
                {

                    .name = "Settings",
                    .target = UI_VIEW_SETTINGS,
                    .icon_name = SETTINGS_ICON_16x16,
                    .icon_width = 16,
                    .icon_height = 16,
                },
            [MENU_TRANSFER_ITEM] =
                {
                    .name = "File Transfer",
                    .target = UI_VIEW_FILE_TRANSFER,
                    .icon_name = TRANSFER_ICON_15x16,
                    .icon_width = 15,
                    .icon_height = 16,
                },
        },
    .hints =
        {
            [HOME_BUTTON_HINT_RESUME] =
                {
                    .name = BUTTON_HINT_RESUME_NAME,
                    .icon_name = BUTTON_RESUME_16x16,
                    .icon_width = 16,
                    .icon_height = 16,

                },
            [HOME_BUTTON_HINT_SELECT] =
                {
                    .name = BUTTON_HINT_SELECT_NAME,
                    .icon_name = BUTTON_SELECT_16x16,
                    .icon_width = 16,
                    .icon_height = 16,
                },
            [HOME_BUTTON_HINT_UP_DOWN] =
                {
                    .name = BUTTON_HINT_UP_DOWN_NAME,
                    .icon_name = BUTTON_UP_DOWN_24x16,
                    .icon_width = 24,
                    .icon_height = 16,
                },
        },
};

// TODO: To be deleted and replaced by main loop state
static home_state_t home_state = {
    .selected = MENU_BOOKS_ITEM,
    // NOTE: Example of state, to be replaced with real battery percentage
    .overlay =
        {
            .battery =
                {
                    .percentage = 90,
                    .alignment = ALIGN_RIGHT,
                },
            // NOTE: Example of state, to be replaced with real time
            .clock =
                {
                    .t = 1798209726,
                    .alignment = ALIGN_LEFT,
                },

        },
    // NOTE: Example of state, to be replaced with read stat
    .read_progress =
        {
            .book_name = "Awlad Haritna - Nagib Mahfouz",
            .total_pages = 567,
            .current_page = 500,
        },
};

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

        home_components_t *c = (home_components_t *)view->components;
        home_state_t *s = (home_state_t *)view->state;

        uint16_t y =
            ui_render_header(renderer, theme->header_style, s->overlay);

        ui_render_footer(renderer, theme->footer_style, s->overlay);

        if (strcmp("", s->read_progress.book_name) != 0) {
                y = ui_render_read_progress(
                    renderer, 0, y, s->read_progress,
                    theme->home_style.read_progress_style);
        }

        ui_render_menu(renderer, c->menu, HOME_ITEMS_COUNT,
                       theme->home_style.menu_items_style, s->selected, 0, y);

        ui_render_button_hints(renderer, theme->button_hints, c->hints,
                               HOME_BUTTON_HINTS_COUNT, 0, 0);
}

static const ui_view_event_t home_event_table = {
    .render = render,
};

const ui_view_t home_view = {
    .state = &home_state,
    .components = &home_components,
    .event_table = home_event_table,
};
