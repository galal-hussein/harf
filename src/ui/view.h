#ifndef HARF_UI_VIEW
#define HARF_UI_VIEW

#include "renderer.h"
#include "ui/theme.h"

#include <stdint.h>

typedef enum : uint8_t {
        UI_VIEW_INTRO, // 0
        UI_VIEW_HOME,
        UI_VIEW_READER,
        UI_VIEW_SETTINGS,
        UI_VIEW_BOOKS,
        UI_VIEW_FILE_TRANSFER,
        UI_VIEWS_COUNT,
} ui_view_id;

typedef struct _ui_view_t ui_view_t;
typedef struct _ui_view_event_t ui_view_event_t;

struct _ui_view_event_t {
        void (*render)(const ui_view_t *view, renderer_t *renderer,
                       const ui_theme_t *theme);
        void (*on_enter)(ui_view_t *view, renderer_t *renderer);
};

struct _ui_view_t {
        const void *components;
        void *state;
        const ui_view_event_t event_table;
};

extern const ui_view_t *ui_views[];

#endif
