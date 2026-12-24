#include "theme.h"

static const ui_theme_t harf = {
    .home_style =
        {
            .menu_style = MENU_TABLE_STYLE,
            .menu_items_style =
                {
                    .line_spacing = 4,
                    .line_thickness = 2,
                    .margins =
                        {
                            .top = 40,
                            .left = 5,
                        },
                    .centered = true,
                    .font = &noto_sans_regular_14pt,
                },
        },
    .header_style =
        {
            .line_thickness = 2,
            .margins =
                {
                    .left = 10,
                    .right = 10,
                    .top = 20,
                },
        },
    .footer_style =
        {
            .line_thickness = 2,
            .margins =
                {
                    .left = 10,
                    .right = 10,
                    .top = 20,
                },
        },
    .title_style =
        {
            .margins =
                {
                    .left = 5,
                    .top = 20,
                },
            .line_spacing = 0,
            .font = &noto_sans_bold_16pt,
        },
    .menu_items_style =
        {
            .line_spacing = 2,
            .margins =
                {
                    .top = 40,
                    .left = 5,
                },
            .centered = false,
            .font = &noto_sans_regular_12pt,
        },
    .button_hints =
        {
            .rounded = false,
            .fit_screen = true,
            .height = 30,
            .width = 40,
            .centered = false,
            .font = &noto_sans_regular_10pt,
            .space = 4,
            .margins =
                {
                    .left = 2,
                    .right = 2,
                    .bottom = 30,
                },
        },
};

const ui_theme_t *const ui_themes[UI_THEMES_COUNT] = {
    [UI_THEME_HARF] = &harf,
};
