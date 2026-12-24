#include "icons.h"

#include "battery.h"
#include "logo.h"

#include <stdint.h>

const uint8_t *const icons[ICONS_COUNT] = {
    [BATTERY_FULL_24x24] = battery_full_24x24,
    [BATTERY_MEDIUM_24x24] = battery_medium_24x24,
    [BATTERY_LOW_24x24] = battery_low_24x24,
    [LOGO_LONG_204x84] = logo_long_204x84,
    [LOGO_SHORT_136x151] = logo_short_136x151,
};
