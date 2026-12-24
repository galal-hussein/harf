#ifndef HARF_ICONS
#define HARF_ICONS

#include <stdint.h>

typedef enum : uint8_t {
        BATTERY_FULL_24x24,
        BATTERY_MEDIUM_24x24,
        BATTERY_LOW_24x24,
        LOGO_LONG_204x84,
        LOGO_SHORT_136x151,
        ICONS_COUNT,
} icon_name;

extern const uint8_t *const icons[ICONS_COUNT];

#endif
