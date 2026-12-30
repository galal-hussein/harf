#include "ui.h"

#include "fonts.h"
#include "geometry.h"
#include "icons.h"
#include "renderer.h"
#include "ui/settings.h"
#include "ui/theme.h"

#include <esp_log.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>

static constexpr char HARF_LOG_TAG[] = "harf_log_ui";

static void ui_render_time(renderer_t *renderer, uint16_t x, uint16_t y,
                           ui_clock_state_t clock, const gylph_font_t *font) {
        char strftime_buf[16];
        struct tm timeinfo;

        localtime_r(&clock.t, &timeinfo);
        strftime(strftime_buf, sizeof(strftime_buf), "%H:%M", &timeinfo);

        draw_text(renderer, x, y, strftime_buf, font);
}

static uint16_t get_horizontal_alignment(renderer_t *renderer,
                                         ui_margins_t margins,
                                         ui_alignment_type alignment,
                                         uint16_t w) {
        uint16_t aligned_x;
        switch (alignment) {
                case ALIGN_LEFT:
                        aligned_x = margins.left;
                        break;
                case ALIGN_CENTER:
                        aligned_x = (get_display_width(renderer) - w) / 2;
                        break;
                case ALIGN_RIGHT:
                        aligned_x =
                            get_display_width(renderer) - margins.right - w;
                        break;
                default:
                        aligned_x = margins.left;
        }

        return aligned_x;
}

static void ui_render_battery(renderer_t *renderer, uint16_t x, uint16_t y,
                              ui_battery_state_t battery,
                              const gylph_font_t *font) {
        char str_buf[6];
        snprintf(str_buf, sizeof(str_buf), "%d%%", battery.percentage);
        x = x + text_width("100%", font) - text_width(str_buf, font);
        draw_text(renderer, x, y, str_buf, font);
        const uint8_t *icon_bmp;
        if (battery.percentage == 0) {
                icon_bmp = icons[BATTERY_0_19x8];
        } else if (battery.percentage > 0 && battery.percentage <= 20) {
                icon_bmp = icons[BATTERY_20_19x8];
        } else if (battery.percentage > 20 && battery.percentage <= 40) {
                icon_bmp = icons[BATTERY_40_19x8];
        } else if (battery.percentage > 40 && battery.percentage <= 60) {
                icon_bmp = icons[BATTERY_60_19x8];
        } else if (battery.percentage > 60 && battery.percentage <= 80) {
                icon_bmp = icons[BATTERY_80_19x8];
        } else if (battery.percentage > 80) {
                icon_bmp = icons[BATTERY_100_19x8];
        } else {
                icon_bmp = icons[BATTERY_0_19x8];
        }

        x += text_width(str_buf, font) + 3;
        y -= (font->ascent + 8) / 2;
        draw_bmp(renderer, icon_bmp, x, y, 19, 8);
}

uint16_t ui_render_header(renderer_t *renderer, ui_header_style_t header,
                          ui_overlay_state_t overlay) {

        uint16_t y = (header.margins.top + header.font->ascent) / 2;
        if (overlay.clock.t > 0) {
                uint16_t w = text_width("23:99", header.font);
                uint16_t time_x = get_horizontal_alignment(
                    renderer, header.margins, overlay.clock.alignment, w);
                ui_render_time(renderer, time_x, y, overlay.clock, header.font);
        }

        if (overlay.battery.percentage >= 0) {
                uint16_t w = text_width("100%", header.font) +
                             21; // 100% + battery icon width + padding
                uint16_t battery_x = get_horizontal_alignment(
                    renderer, header.margins, overlay.battery.alignment, w);

                ui_render_battery(renderer, battery_x, y, overlay.battery,
                                  header.font);
        }

        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "renderer or framebuffer is nil");
                return 0;
        }

        y = header.margins.top + 1;
        uint16_t x_left = header.margins.left + 1;
        uint16_t x_right =
            get_display_width(renderer) - header.margins.right - 1;
        for (uint16_t i = 0; i < header.line_thickness; i++) {
                draw_line(renderer, x_left, y, x_right, y);
                y += 1;
        }
        return y + 1;
}

// TODO: overlay rendering for the battery and clock
uint16_t ui_render_footer(renderer_t *renderer, ui_footer_style_t footer,
                          ui_overlay_state_t overlay) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "renderer or framebuffer is nil");
                return 0;
        }

        uint16_t y = get_display_height(renderer) - footer.margins.top;
        uint16_t x_left = footer.margins.left + 1;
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
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "renderer or framebuffer is nil");
                return 0;
        }
        y += title.margins.top + 1;
        x += title.margins.left + 1;
        draw_text(renderer, x, y, title_text, title.font);

        return y + title.font->advance_y + 1;
}

static void ui_render_button_rect(renderer_t *renderer,
                                  ui_button_hints_style_t buttons, uint16_t x,
                                  uint16_t y) {

        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "renderer or framebuffer is nil");
                return;
        }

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
                w = (renderer->fb->width - (3 * buttons.word_space) -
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
                             ((4 * w) + (3 * buttons.word_space))) /
                            2;
                }
        }

        for (uint8_t i = 0; i < 4; i++) {
                draw_rectangle(renderer, x, y, w, h);
                x += w + buttons.word_space;
        }
}

static void ui_render_button_hints_bar(renderer_t *renderer,
                                       ui_button_hints_style_t hints_style,
                                       const ui_button_hint_t *hints,
                                       uint8_t hints_size, uint16_t x,
                                       uint16_t y) {

        x = 0;
        y = get_display_height(renderer) - hints_style.height;

        uint16_t l = get_display_width(renderer) - 1,
                 h = hints_style.height - 1;

        uint16_t icon_height = hints[0].icon_height;
        uint16_t text_y = y + ((hints_style.font->ascent + h + 1) / 2);
        uint16_t icon_y = y + ((h + 1 - icon_height) / 2);

        draw_filled_rectangle(renderer, x, y, l, h);

        y += hints_style.margins.top;
        renderer->inverted = !renderer->inverted;

        // start
        x = hints_style.margins.left;

        for (uint8_t i = 0; i < hints_size; i++) {
                ui_button_hint_t hint = hints[i];

                // icon
                draw_bmp(renderer, icons[hint.icon_name], x, icon_y,
                         hint.icon_width, hint.icon_height);
                x += hint.icon_width + hints_style.word_space + 1;

                // text
                uint16_t w = text_width(hint.name, hints_style.font);
                draw_text(renderer, x, text_y, hint.name, hints_style.font);
                x += w + hints_style.word_space;
        }

        renderer->inverted = !renderer->inverted;
};

void ui_render_button_hints(renderer_t *renderer,
                            ui_button_hints_style_t hints_style,
                            const ui_button_hint_t *hints, uint8_t hints_size,
                            uint16_t x, uint16_t y) {
        if (renderer == nullptr) {
                ESP_LOGE(HARF_LOG_TAG,
                         "failed to renderer button hints, renderer is nil");
                return;
        }

        switch (hints_style.type) {
                case BAR_BUTTON_HINTS:
                        ui_render_button_hints_bar(renderer, hints_style, hints,
                                                   hints_size, x, y);
                        break;
                case RECT_BUTTON_HINTS:
                        ui_render_button_rect(renderer, hints_style, x, y);
                        break;
        }
}

static uint16_t get_menu_maximum_width(ui_menu_items_style_t list_style,
                                       const ui_menu_item_t *list,
                                       const uint16_t list_size) {
        // get maximum width of items
        uint16_t max_w = 0;
        for (uint8_t i = 0; i < (uint8_t)list_size; i++) {
                uint16_t width = text_width(list[i].name, list_style.font) +
                                 list[i].icon_width + 1;
                if (width > max_w) {
                        max_w = width;
                }
        }

        return max_w;
}

uint16_t ui_render_menu(renderer_t *renderer, const ui_menu_item_t *list,
                        const uint16_t list_size,
                        ui_menu_items_style_t list_style, uint8_t selected,
                        uint16_t x, uint16_t y) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "renderer or framebuffer is nil");
                return 0;
        }

        // get maximum width of items
        uint16_t max_w = get_menu_maximum_width(list_style, list, list_size);

        switch (list_style.alignment) {
                case ALIGN_LEFT:
                        x += 1;
                        break;
                case ALIGN_CENTER:
                        x = (get_display_width(renderer) - max_w) / 2;
                        break;
                case ALIGN_RIGHT:
                        x = get_display_width(renderer) - x;
                        break;
                default:
                        x += list_style.margins.left + 1;
        }

        y += list_style.margins.top + 1;
        uint16_t text_y = y + list_style.font->ascent;
        uint16_t icon_y = y;
        bool selected_drawn = false;
        for (uint8_t i = 0; i < (uint8_t)list_size; i++) {
                if (i == selected) {
                        uint16_t h = list_style.font->ascent +
                                     list_style.font->descent + 1;
                        draw_filled_rectangle(renderer, 0, icon_y - 2,
                                              get_display_width(renderer) - 1,
                                              h);
                        renderer->inverted = !renderer->inverted;
                        selected_drawn = true;
                }

                uint16_t n_x = x + list_style.margins.left + 1;

                ui_menu_item_t item = list[i];

                // icon
                draw_bmp(renderer, icons[item.icon_name], n_x, icon_y,
                         item.icon_width, item.icon_height);

                n_x += item.icon_width + list_style.word_space;

                uint16_t text_w = text_width(item.name, list_style.font);

                uint16_t text_size = ((get_display_width(renderer) - n_x -
                                       list_style.margins.right) *
                                      strlen(item.name)) /
                                     text_w;

                ESP_LOGD(HARF_LOG_TAG,
                         "text len: %d, text width in pixels: %d, limit: %d",
                         text_size, text_w,
                         get_display_width(renderer) - n_x -
                             list_style.margins.right);

                if (text_w >= get_display_width(renderer) - n_x -
                                  list_style.margins.right) {
                        draw_ntext(renderer, n_x, text_y, item.name,
                                   list_style.font, text_size);
                } else {
                        draw_text(renderer, n_x, text_y, item.name,
                                  list_style.font);
                }

                // text

                text_y += list_style.font->advance_y;
                icon_y += list_style.font->advance_y;
                if (selected_drawn) {
                        renderer->inverted = !renderer->inverted;
                        selected_drawn = false;
                }
        }

        return y;
}

uint16_t ui_render_logo(renderer_t *renderer, uint16_t x, uint16_t y,
                        ui_logo_t logo) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "renderer or framebuffer is nil");
                return 0;
        }
        draw_bmp(renderer, icons[logo.name], x, y, logo.width, logo.height);

        return y + logo.height + 20;
}

uint16_t ui_render_read_progress(renderer_t *renderer, uint16_t x, uint16_t y,
                                 ui_read_progress_t progress,
                                 ui_read_progress_style_t progress_style) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "renderer or framebuffer is nil");
                return 0;
        }

        y += progress_style.margins.top;

        // rectangle box
        uint16_t l = get_display_width(renderer) - progress_style.margins.left -
                     progress_style.margins.right;
        uint16_t h = get_display_height(renderer) / 4;

        x = (get_display_width(renderer) - l) / 2;

        ESP_LOGD(HARF_LOG_TAG, "length: %d, height: %d, x: %d, y: %d", l, h, x,
                 y);

        if (progress_style.r > 0) {
                draw_round_rectangle(renderer, x, y, l, h, progress_style.r);
        } else {
                draw_rectangle(renderer, x, y, l, h);
        }

        // porgress stats
        uint16_t stat_x = x + progress_style.margins.left;
        uint16_t stat_y = y + progress_style.book_name_font->advance_y;

        draw_text(renderer, stat_x, stat_y, "Now Reading",
                  progress_style.title_font);

        // book name
        uint16_t text_w =
            text_width(progress.book_name, progress_style.book_name_font);

        stat_y += progress_style.book_name_font->advance_y;
        if (text_w >= l - 2) {
                uint16_t text_size =
                    l * (strlen(progress.book_name) - 2) / text_w;
                draw_ntext(renderer, stat_x, stat_y, progress.book_name,
                           progress_style.book_name_font, text_size);
        } else {
                draw_text(renderer, stat_x, stat_y, progress.book_name,
                          progress_style.book_name_font);
        }

        // draw progress bar
        stat_y += progress_style.book_name_font->advance_y;

        uint16_t p_bar_l =
            l - progress_style.margins.left - progress_style.margins.right;
        uint16_t p_bar_h = 10;

        if ((y + h - stat_y) > p_bar_h) {
                draw_rectangle(renderer, stat_x, stat_y, p_bar_l, p_bar_h);

                uint16_t f_bar_l =
                    progress.current_page * p_bar_l / progress.total_pages;

                draw_filled_rectangle(renderer, stat_x, stat_y, f_bar_l,
                                      p_bar_h);
        }

        return y + h + 1;
}

uint16_t ui_render_settings_menu(renderer_t *renderer,
                                 const ui_settings_item_t *settings,
                                 uint16_t settings_size,
                                 ui_settings_style_t settings_style,
                                 ui_settings_item_t *state, uint8_t selected,
                                 uint16_t x, uint16_t y) {
        if (renderer == nullptr || renderer->fb == nullptr) {
                ESP_LOGE(HARF_LOG_TAG, "renderer or framebuffer is nil");
                return 0;
        }

        y += settings_style.margins.top + 1;

        bool selected_drawn = false;
        for (uint8_t i = 0; i < (uint8_t)settings_size; i++) {
                if (i == selected) {
                        uint16_t h = settings_style.font->ascent +
                                     settings_style.font->descent + 1;
                        draw_filled_rectangle(
                            renderer, 0, y - settings_style.font->ascent,
                            get_display_width(renderer) - 1, h);
                        renderer->inverted = !renderer->inverted;
                        selected_drawn = true;
                }

                ui_settings_item_t item = settings[i];
                ui_settings_item_t s = state[i];

                ESP_LOGD(HARF_LOG_TAG, "x is %d, y is %d, item_name is %s", x,
                         y, item.name);
                // text
                draw_text(renderer, x, y, item.name, settings_style.font);

                char text[32];
                // check type
                switch (item.type) {
                        case SETTINGS_ITEM_CHOICE:
                                strcpy(text, s.choice);
                                break;
                        case SETTINGS_ITEM_TOGGLE:
                                if (s.toggle) {
                                        strcpy(text, SETTINGS_ITEM_TOGGLE_ON);
                                } else {
                                        strcpy(text, SETTINGS_ITEM_TOGGLE_OFF);
                                }
                                break;
                        case SETTINGS_ITEM_TARGET:
                                break;
                }
                uint16_t text_w = text_width(text, settings_style.font);
                uint16_t value_x = get_display_width(renderer) - text_w;

                draw_text(renderer, value_x, y, text, settings_style.font);

                y += settings_style.font->advance_y;

                if (selected_drawn) {
                        renderer->inverted = !renderer->inverted;
                        selected_drawn = false;
                }
        }

        return y;
}
