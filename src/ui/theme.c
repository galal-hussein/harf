#include "theme.h"

#include "fonts.h"

const ui_theme_t *const ui_themes[UI_THEMES_COUNT] = {
    [UI_THEME_HARF] = &harf,
};

const ui_theme_t harf = {
    .header_style =
        {
            .margins =
                {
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
            .font = &noto_sans_bold_14pt,
        },
    .list_style =
        {
            .line_spacing = 2,
            .margins =
                {
                    .top = 40,
                    .left = 5,
                },
            .centered = true,
            .font = &noto_sans_regular_12pt,
        },
    .button_hints =
        {
            .rounded = false,
            .fit_screen = false,
            .height = 30,
            .width = 40,
            .centered = true,
            .font = &noto_sans_regular_10pt,
            .space = 4,
            .margins =
                {
                    .left = 2,
                    .right = 2,
                    .bottom = 2,
                },
        },
};
