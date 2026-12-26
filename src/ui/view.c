#include "view.h"

#include "ui/home.h"
#include "ui/intro.h"

const ui_view_t *ui_views[UI_VIEWS_COUNT] = {
    [UI_VIEW_INTRO] = &intro_view,
    [UI_VIEW_HOME] = &home_view,
};
