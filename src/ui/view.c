#include "view.h"

#include "ui/books.h"
#include "ui/home.h"
#include "ui/intro.h"
#include "ui/settings.h"

const ui_view_t *ui_views[UI_VIEWS_COUNT] = {
    [UI_VIEW_INTRO] = &intro_view,
    [UI_VIEW_HOME] = &home_view,
    [UI_VIEW_SETTINGS] = &settings_view,
    [UI_VIEW_BOOKS] = &books_view,
};
