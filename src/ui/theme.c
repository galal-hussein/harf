#include "theme.h"

#include "fonts.h"

static const ui_theme_t harf = {
    .intro_style =
        {
            .font = &noto_sans_regular_12pt,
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
        },

    .home_style =
        {
            .menu_style = MENU_TABLE_STYLE,
            .menu_items_style =
                {
                    .line_spacing = 4,
                    .word_space = 5,
                    .margins =
                        {
                            .top = 10,
                            .left = 5,
                        },
                    .alignment = ALIGN_CENTER,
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
            .font = &noto_sans_bold_8pt,
        },
    .footer_style =
        {
            .line_thickness = 0,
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
            .alignment = ALIGN_CENTER,
            .font = &noto_sans_regular_12pt,
        },
    .button_hints =
        {
            .type = BAR_BUTTON_HINTS,
            .fit_screen = true,
            .height = 32,
            .font = &noto_sans_bold_12pt,
            .word_space = 5,
            .margins =
                {
                    .left = 5,
                    .right = 5,
                    .top = 14,
                    .bottom = 30,
                },
        },
};

const ui_theme_t *const ui_themes[UI_THEMES_COUNT] = {
    [UI_THEME_HARF] = &harf,
};
