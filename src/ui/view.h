#ifndef HARF_UI_VIEW
#define HARF_UI_VIEW

#include "renderer.h"
#include "ui/theme.h"

#include <stdint.h>

typedef enum : uint8_t {
        UI_VIEW_HOME, // 0
        UI_VIEW_FILE_BROWSER,
        UI_VIEW_SETTINGS,
        UI_VIEW_LIBRARY,
        UI_VIEW_FILE_TRANSFER,
        UI_VIEWS_COUNT,
} ui_view_id;

typedef struct _ui_item ui_item_t;
typedef struct _ui_view ui_view_t;

struct _ui_item {
        const char *name;
        const ui_view_id target;
};

struct _ui_view {
        const char *name;
        const ui_item_t *ui_items;
        const uint16_t ui_items_size;
        bool header_enabled;
        bool title_enabled;
        bool button_hints_enabled;
};

// views declaration
extern const ui_view_t home_view;
extern const ui_view_t settings_view;

extern const ui_view_t *const ui_views[];

void ui_render_view(renderer_t *renderer, const ui_theme_t *theme,
                    const ui_view_t *view);

#endif
