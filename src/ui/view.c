#include "view.h"

#include "fonts.h"
#include "geometry.h"
#include "renderer.h"
#include "ui/theme.h"

#include <esp_log.h>
#include <stdint.h>

static constexpr char HARF_LOG_TAG[] = "harf_log_ui_view";

const ui_view_t *const ui_views[UI_VIEWS_COUNT] = {
    [UI_VIEW_HOME] = &home_view,
};

static uint16_t ui_render_header(renderer_t *renderer, ui_header_style_t header,
                                 uint16_t x, uint16_t y) {
        y += header.margins.top + 1;
        uint16_t x_left = x + header.margins.left + 1;
        uint16_t x_right = renderer->fb->width - header.margins.right - 1;
        for (uint16_t i = 0; i < header.line_thickness; i++) {
                draw_line(renderer, x_left, y, x_right, y);
                y += 1;
        }
        return y + 1;
}

static uint16_t ui_render_page_title(renderer_t *renderer,
                                     ui_title_style_t title,
                                     const char *title_text, uint16_t x,
                                     uint16_t y) {
        y += title.margins.top + 1;
        x += title.margins.left + 1;
        draw_text(renderer, x, y, title_text, title.font);

        return y + title.font->advance_y + 1;
}

static void ui_render_button_hints(renderer_t *renderer,
                                   ui_button_hints_style_t buttons, uint16_t x,
                                   uint16_t y) {
        y = renderer->fb->height - buttons.height - buttons.margins.bottom - 1;
        x += buttons.margins.left + 1;

        uint16_t h = buttons.height;
        uint16_t w = buttons.width;
        /*
	 * if fit screen then the width calc is
	 * |--margin_left--[button]--space--[button]--space--[button]--space--[button]--margin_right--|
	 * w = (screen_width - (3*spaces)- margin_left - margin_right) / 4
	 * */
        if (buttons.fit_screen) {
                w = (renderer->fb->width - (3 * buttons.space) -
                     buttons.margins.left - buttons.margins.right) /
                    4;
        } else {
                if (buttons.centered) {
                        /*
			 * if buttons are centered and not fit screen
			 * then the x would have to start at 
			 * (screen_width - <total buttons width (incl spaces)>) /2
			*/
                        x = (renderer->fb->width -
                             ((4 * w) + (3 * buttons.space))) /
                            2;
                }
        }

        for (uint8_t i = 0; i < 4; i++) {
                draw_rectangle(renderer, x, y, w, h);
                x += w + buttons.space;
        }
}

static uint16_t ui_render_list(renderer_t *renderer, ui_list_style_t list,
                               const ui_item_t *ui_items,
                               const uint16_t ui_items_size, uint16_t x,
                               uint16_t y) {
        y += list.margins.top + 1;
        x += list.margins.left + 1;
        for (uint16_t i = 0; i < ui_items_size; i++) {
                uint16_t n_x = x;
                if (list.centered) {
                        n_x = (renderer->fb->width -
                               text_width(ui_items[i].name, list.font)) /
                              2;
                }
                draw_text(renderer, n_x, y, ui_items[i].name, list.font);
                y += list.font->advance_y + list.line_spacing;
        }

        return y;
}

void ui_render_view(renderer_t *renderer, const ui_theme_t *theme,
                    const ui_view_t *view) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "renderer or renderer component is nil");
                return;
        }

        if (view == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "view is nil");
                return;
        }

        // start from 0,0 position to draw the view
        uint16_t x = 0, y = 0;

        // using advance y of the regular active font as our increment
        // TODO: use the display width/height as relative metric for elements.
        // draw header
        if (view->header_enabled) {
                y = ui_render_header(renderer, theme->header_style, x, y);
        }

        // draw view name
        if (view->title_enabled) {
                y = ui_render_page_title(renderer, theme->title_style,
                                         view->name, x, y);
        }

        // draw list items
        y = ui_render_list(renderer, theme->list_style, view->ui_items,
                           view->ui_items_size, x, y);

        if (view->button_hints_enabled) {
                ui_render_button_hints(renderer, theme->button_hints, x, y);
        }
}
