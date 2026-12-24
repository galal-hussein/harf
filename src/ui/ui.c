#include "ui.h"

#include "fonts.h"
#include "geometry.h"
#include "renderer.h"
#include "ui/theme.h"

#include <esp_log.h>
#include <stdint.h>

static uint16_t ui_render_separator(renderer_t *renderer,
                                    uint16_t line_thickness, uint16_t x0,
                                    uint16_t x1, uint16_t y) {
        for (uint16_t i = 0; i < line_thickness; i++) {
                draw_line(renderer, x0, y, x1, y);
                y += 1;
        }

        return y;
}

uint16_t ui_render_header(renderer_t *renderer, ui_header_style_t header,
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

uint16_t ui_render_footer(renderer_t *renderer, ui_footer_style_t footer,
                          uint16_t x, uint16_t y) {
        y = get_display_height(renderer) - footer.margins.top;
        uint16_t x_left = x + footer.margins.left + 1;
        uint16_t x_right =
            get_display_width(renderer) - footer.margins.right - 1;
        for (uint16_t i = 0; i < footer.line_thickness; i++) {
                draw_line(renderer, x_left, y, x_right, y);
                y -= 1;
        }
        return y - 1;
}

uint16_t ui_render_page_title(renderer_t *renderer, ui_title_style_t title,
                              const char *title_text, uint16_t x, uint16_t y) {
        y += title.margins.top + 1;
        x += title.margins.left + 1;
        draw_text(renderer, x, y, title_text, title.font);

        return y + title.font->advance_y + 1;
}

void ui_render_button_hints(renderer_t *renderer,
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

uint16_t ui_render_menu(renderer_t *renderer, ui_menu_items_style_t list,
                        const ui_menu_item_t *ui_items,
                        const uint16_t ui_items_size, uint16_t x, uint16_t y) {
        y += list.margins.top + 1;
        x += list.margins.left + 1;

        uint16_t max_w = 0;
        if (list.line_thickness > 0) {
                for (uint16_t i = 0; i < ui_items_size; i++) {
                        uint16_t text_w =
                            text_width(ui_items[i].name, list.font);
                        if (text_w > max_w) {
                                max_w = text_w;
                        }
                }
        }

        uint16_t sep_x = (get_display_width(renderer) - max_w) / 2;
        ui_render_separator(renderer, list.line_thickness, sep_x,
                            sep_x + max_w + 1, y - list.font->advance_y + 4);

        for (uint16_t i = 0; i < ui_items_size; i++) {
                uint16_t n_x = x;
                uint16_t text_w = text_width(ui_items[i].name, list.font);
                if (list.centered) {
                        n_x = (get_display_width(renderer) - text_w) / 2;
                }

                draw_text(renderer, n_x, y, ui_items[i].name, list.font);

                uint16_t advancy_y = list.font->advance_y + list.line_spacing;

                ui_render_separator(renderer, list.line_thickness, sep_x,
                                    sep_x + max_w + 1, y + (advancy_y / 2) - 4);

                y += advancy_y;
        }

        return y;
}
