#include "settings.h"

#include "icons.h"
#include "renderer.h"
#include "ui.h"
#include "ui/theme.h"
#include "ui/view.h"

#include <esp_log.h>
#include <stdint.h>

#define SETTINGS_VIEW_NAME ""

static constexpr char HARF_LOG_TAG[] = "harf_log_ui_settings";

static const settings_components_t settings_components = {
    .view_name = SETTINGS_VIEW_NAME,
    .settings =
        {
            [SETTINGS_SHOW_BATTERY] =
                {
                    .name = SETTINGS_SHOW_BATTERY_NAME,
                    .type = SETTINGS_ITEM_TOGGLE,
                },
            [SETTINGS_BATTERY_ALIGNMENT] =
                {
                    .name = SETTINGS_BATTERY_ALIGNMENT_NAME,
                    .type = SETTINGS_ITEM_CHOICE,
                },

            [SETTINGS_SHOW_CLOCK] =
                {
                    .name = SETTINGS_SHOW_CLOCK_NAME,
                    .type = SETTINGS_ITEM_TOGGLE,
                },
            [SETTINGS_CLOCK_ALIGNMENT] =
                {
                    .name = SETTINGS_CLOCK_ALIGNMENT_NAME,
                    .type = SETTINGS_ITEM_CHOICE,
                },
            [SETTINGS_TIMEZONE] =
                {
                    .name = SETTINGS_TIMEZONE_NAME,
                    .type = SETTINGS_ITEM_CHOICE,
                },
            [SETTINGS_THEME] =
                {
                    .name = SETTINGS_THEME_NAME,
                    .type = SETTINGS_ITEM_CHOICE,
                },
        },
    .hints =
        {
            [SETTINGS_BUTTON_HINT_BACK] =
                {
                    .name = BUTTON_HINT_BACK_NAME,
                    .icon_name = BUTTON_BACK_16x16,
                    .icon_width = 16,
                    .icon_height = 16,

                },
            [SETTINGS_BUTTON_HINT_SELECT] =
                {
                    .name = BUTTON_HINT_SELECT_NAME,
                    .icon_name = BUTTON_SELECT_16x16,
                    .icon_width = 16,
                    .icon_height = 16,
                },
            [SETTINGS_BUTTON_HINT_UP_DOWN] =
                {
                    .name = BUTTON_HINT_UP_DOWN_NAME,
                    .icon_name = BUTTON_UP_DOWN_24x16,
                    .icon_width = 24,
                    .icon_height = 16,
                },
        },

};

// TODO: To be removed and sent to the renderer from the main loop
static settings_state_t settings_state = {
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
    .selected = SETTINGS_SHOW_CLOCK,
    // NOTE: Example of state, to be replaced with real battery percentage
    .settings =
        {
            [SETTINGS_SHOW_BATTERY] =
                {
                    .name = SETTINGS_SHOW_BATTERY_NAME,
                    .toggle = true,
                    .type = SETTINGS_ITEM_TOGGLE,
                },
            [SETTINGS_BATTERY_ALIGNMENT] =
                {
                    .name = SETTINGS_BATTERY_ALIGNMENT_NAME,
                    .choice = ALIGN_RIGHT_NAME,
                    .type = SETTINGS_ITEM_CHOICE,
                },

            [SETTINGS_SHOW_CLOCK] =
                {
                    .name = SETTINGS_SHOW_CLOCK_NAME,
                    .toggle = true,
                    .type = SETTINGS_ITEM_TOGGLE,
                },
            [SETTINGS_CLOCK_ALIGNMENT] =
                {
                    .name = SETTINGS_CLOCK_ALIGNMENT_NAME,
                    .choice = ALIGN_LEFT_NAME,
                    .type = SETTINGS_ITEM_CHOICE,
                },
            [SETTINGS_TIMEZONE] =
                {
                    .name = SETTINGS_TIMEZONE_NAME,
                    .choice = "cairo",
                    .type = SETTINGS_ITEM_CHOICE,
                },
            [SETTINGS_THEME] =
                {
                    .name = SETTINGS_THEME_NAME,
                    .choice = "harf",
                    .type = SETTINGS_ITEM_CHOICE,
                },

        },
};

// TODO: common renderer in settings.c for all settings subviews
// and copy all settings in a separate ui module settings/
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

        settings_components_t *c = (settings_components_t *)view->components;
        settings_state_t *s = (settings_state_t *)view->state;

        uint16_t y =
            ui_render_header(renderer, theme->header_style, s->overlay);

        uint16_t x = theme->settings_style.margins.left + 1;

        ui_render_footer(renderer, theme->footer_style, s->overlay);

        y = ui_render_page_title(renderer, theme->settings_style.title_style,
                                 SETTINGS_VIEW_NAME, x, y);

        ui_render_settings_menu(renderer, c->settings, SETTINGS_ITEMS_COUNT,
                                theme->settings_style, s->settings, s->selected,
                                x, y);

        ui_render_button_hints(renderer, theme->button_hints, c->hints,
                               SETTINGS_BUTTON_HINTS_COUNT, 0, 0);
}

static const ui_view_event_t settings_event_table = {
    .render = render,
};

const ui_view_t settings_view = {
    .state = &settings_state,
    .components = &settings_components,
    .event_table = settings_event_table,
};
