#ifndef HARF_UI_INTRO
#define HARF_UI_INTRO

#include "ui/ui.h"
#include "view.h"

typedef struct {
        const char view_name[256];
} intro_components_t;

typedef struct {
        ui_logo_t logo;
        char version[32];
} intro_state_t;

extern const ui_view_t intro_view;

#endif
