#include "icons.h"

#include "battery.h"
#include "buttons.h"
#include "logo.h"
#include "menu.h"

#include <stdint.h>

const uint8_t *const icons[ICONS_COUNT] = {
    [BATTERY_100_19x8] = battery_100_19x8,
    [BATTERY_80_19x8] = battery_80_19x8,
    [BATTERY_60_19x8] = battery_60_19x8,
    [BATTERY_40_19x8] = battery_40_19x8,
    [BATTERY_20_19x8] = battery_20_19x8,
    [BATTERY_0_19x8] = battery_0_19x8,
    [BOOK_ICON_15x16] = book_icon_15x16,
    [READ_ICON_17x16] = read_icon_17x16,
    [SETTINGS_ICON_16x16] = settings_icon_16x16,
    [TRANSFER_ICON_15x16] = transfer_icon_15x16,
    [BUTTON_BACK_16x16] = button_back_16x16,
    [BUTTON_SELECT_16x16] = button_select_16x16,
    [BUTTON_UP_16x16] = button_up_16x16,
    [BUTTON_DOWN_16x16] = button_down_16x16,
    [BUTTON_UP_DOWN_24x16] = button_up_down_24x16,
    [BUTTON_RESUME_16x16] = button_resume_16x16,
    [LOGO_LONG_204x84] = logo_long_204x84,
    [LOGO_SHORT_102x113] = logo_short_102x113,
};
