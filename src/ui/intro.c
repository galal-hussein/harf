#include "intro.h"

#include "icons.h"
#include "renderer.h"
#include "ui.h"
#include "ui/theme.h"
#include "ui/view.h"

#include <esp_log.h>
#include <stdint.h>

#define INTRO_VIEW_NAME "intro"

static constexpr char HARF_LOG_TAG[] = "harf_log_ui_intro";

static const intro_components_t intro_components = {
    .view_name = INTRO_VIEW_NAME,
};

static intro_state_t intro_state = {
    .logo =
        {

            .name = LOGO_LONG_204x84,
            .width = 204,
            .height = 84,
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

        intro_state_t *state = (intro_state_t *)view->state;

        //ui_render_header(renderer, theme->header_style, , 0);

        //ui_render_footer(renderer, theme->intro_style.footer_style);

        uint16_t x = (get_display_width(renderer) - state->logo.width) / 2,
                 y = (get_display_height(renderer) - state->logo.height) / 2;

        y = ui_render_logo(renderer, x, y, state->logo);

        draw_text(renderer, x, y, HARF_VERSION, theme->intro_style.font);
}

static const ui_view_event_t intro_event_table = {
    .render = render,
};

const ui_view_t intro_view = {
    .state = &intro_state,
    .components = &intro_components,
    .event_table = intro_event_table,
};
