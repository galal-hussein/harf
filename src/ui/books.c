#include "books.h"

#include "icons.h"
#include "ui/theme.h"
#include "ui/ui.h"
#include "ui/view.h"

#include <esp_log.h>
#include <stdint.h>

#define BOOKS_VIEW_NAME "Books"

static constexpr char HARF_LOG_TAG[] = "harf_log_ui_settings";

static const books_components_t books_components = {
    .view_name = BOOKS_VIEW_NAME,
    .hints =
        {
            [BOOKS_BUTTON_HINT_BACK] =
                {
                    .name = BUTTON_HINT_BACK_NAME,
                    .icon_name = BUTTON_BACK_16x16,
                    .icon_width = 16,
                    .icon_height = 16,
                },
            [BOOKS_BUTTON_HINT_SELECT] =
                {
                    .name = BUTTON_HINT_SELECT_NAME,
                    .icon_name = BUTTON_SELECT_16x16,
                    .icon_width = 16,
                    .icon_height = 16,
                },
            [BOOKS_BUTTON_HINT_UP_DOWN] =
                {
                    .name = BUTTON_HINT_UP_DOWN_NAME,
                    .icon_name = BUTTON_UP_DOWN_24x16,
                    .icon_width = 24,
                    .icon_height = 16,
                },

        },
};

// TODO: to be removed once the main loop works
// books are supposed to be read from the sd card files
static ui_menu_item_t books[3] = {
    [0] =
        {

            .name = "ALHarafish - Nagib Mahfouz",
            .icon_name = BOOK_ICON_15x16,
            .icon_width = 15,
            .icon_height = 16,
        },
    {

        .name = "Awlad Haritna - Nagib Mahfouz",
        .icon_name = BOOK_ICON_15x16,
        .icon_width = 15,
        .icon_height = 16,
    },
    {

        .name = "Qamar Ala Samarqand - Mansy Qandel",
        .icon_name = BOOK_ICON_15x16,
        .icon_width = 15,
        .icon_height = 16,
    },

};
static books_state_t books_state = {
    .overlay =
        {
            .battery =
                {
                    .percentage = 20,
                    .alignment = ALIGN_RIGHT,
                },
            .clock =
                {
                    .t = 1798209726,
                    .alignment = ALIGN_LEFT,

                },
        },
    .selected = 1,
    .books_size = 3,
    .books = books,
};

static void render(const ui_view_t *view, renderer_t *renderer,
                   const ui_theme_t *theme) {
        if (view == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "failed to render, view is nil");
                return;
        }

        if (renderer == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "failed to render, renderer is nil");
                return;
        }

        if (theme == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "failed to render, theme is nil");
                return;
        }

        books_state_t *s = (books_state_t *)view->state;

        uint16_t y = 0;
        y = ui_render_header(renderer, theme->header_style, s->overlay);

        y = ui_render_page_title(renderer, theme->title_style, BOOKS_VIEW_NAME,
                                 0, y);

        y = ui_render_menu(renderer, s->books, s->books_size,
                           theme->books_style.menu_items_style, s->selected, 0,
                           y);

        books_components_t *c = (books_components_t *)view->components;

        ui_render_button_hints(renderer, theme->button_hints, c->hints,
                               BOOKS_BUTTON_HINTS_COUNT, 0, y);
}

static const ui_view_event_t books_event_table = {
    .render = render,
};

const ui_view_t books_view = {
    .state = &books_state,
    .components = &books_components,
    .event_table = books_event_table,
};
