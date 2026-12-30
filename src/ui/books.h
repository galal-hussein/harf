#ifndef HARF_VIEW_BOOKS
#define HARF_VIEW_BOOKS

#include "ui.h"

typedef enum : uint8_t {
        BOOKS_BUTTON_HINT_BACK,
        BOOKS_BUTTON_HINT_SELECT,
        BOOKS_BUTTON_HINT_UP_DOWN,
        BOOKS_BUTTON_HINTS_COUNT,
} books_button_hint_name;

typedef struct {
        const char view_name[256];
        ui_button_hint_t hints[BOOKS_BUTTON_HINTS_COUNT];
} books_components_t;

// the books must be aligned with the ui items
typedef struct {
        uint8_t selected;
        // TODO: This should be different struct from the books module
        ui_menu_item_t *books;
        uint16_t books_size;
        ui_overlay_state_t overlay;
} books_state_t;

extern const ui_view_t books_view;
#endif
