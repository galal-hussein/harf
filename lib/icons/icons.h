#ifndef HARF_ICONS
#define HARF_ICONS

#include <stdint.h>

typedef enum : uint8_t {
        BATTERY_100_19x8,
        BATTERY_80_19x8,
        BATTERY_60_19x8,
        BATTERY_40_19x8,
        BATTERY_20_19x8,
        BATTERY_0_19x8,
        BOOK_ICON_15x16,
        READ_ICON_17x16,
        SETTINGS_ICON_16x16,
        TRANSFER_ICON_15x16,
        BUTTON_BACK_16x16,
        BUTTON_SELECT_16x16,
        BUTTON_UP_16x16,
        BUTTON_DOWN_16x16,
        BUTTON_UP_DOWN_24x16,
        BUTTON_RESUME_16x16,
        LOGO_LONG_204x84,
        LOGO_SHORT_102x113,
        ICONS_COUNT,
} icon_name;

extern const uint8_t *const icons[ICONS_COUNT];

#endif
