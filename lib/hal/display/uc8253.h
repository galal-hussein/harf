#ifndef HAL_UC8253
#define HAL_UC8253

#include "uc8253_luts.h"

#include <stdint.h>

constexpr uint8_t CMD_PANEL_SETTINGS = 0x00;
constexpr uint8_t CMD_POWER_SETTING = 0x01;
constexpr uint8_t CMD_POWER_OFF = 0x02;
constexpr uint8_t CMD_POWER_ON = 0x04;
constexpr uint8_t CMD_DEEP_SLEEP = 0x07;
constexpr uint8_t CMD_DATA_TRANSMISSION_1 = 0x10;
constexpr uint8_t CMD_DATA_STOP = 0x11;
constexpr uint8_t CMD_DISPLAY_REFRESH = 0x12;
constexpr uint8_t CMD_DATA_TRANSMISSION_2 = 0x13;
constexpr uint8_t CMD_AUTO_SEQUENCE = 0x17;
constexpr uint8_t CMD_LUT_VCOM = 0x20;
constexpr uint8_t CMD_LUT_WW = 0x21;
constexpr uint8_t CMD_LUT_BW = 0x22;
constexpr uint8_t CMD_LUT_WB = 0x23;
constexpr uint8_t CMD_LUT_BB = 0x24;
constexpr uint8_t CMD_PLL_CONTROL = 0x30;
constexpr uint8_t CMD_VCOM_DATA_INTERVAL = 0x50;
constexpr uint8_t CMD_CASCADE_SETTINGS = 0xE0;
constexpr uint8_t CMD_FORCE_TEMP_SET = 0xE5;
constexpr uint8_t CMD_VCOM_DC = 0x82;

typedef enum : uint8_t {
        FULL_REFRESH,
        FAST_REFRESH,
} uc8253_refresh_mode;

/**
 * @brief UC8253 display initialization sequence, the sequence starts with a quick reset,
 * then sending panel setting command 0x00 along with params, and then CDI command.
 *
 * @param refresh_mode Decides the refresh mode settings for the DDX reg.
 *
 */
void uc8253_init(uc8253_refresh_mode refresh_mode);

/**
 * @brief UC8253 deep sleep sequence.
 *
 */
void uc8253_deep_sleep();

/**
 * @brief UC8253 quick clear refresh mode sequence.
 *
 */
void uc8253_quick_clear_refresh_mode();

/**
 * @brief UC8253 display image in either refresh modes.
 *
 * Sends the old frame to DTM1 and the new one to DTM2, so changed pixels
 * use the full or fast LUT's tables. That keeps the net drive the same as in a
 * fast refresh, which keeps the waveforms DC balanced.
 *
 * @param refresh_mode The display refresh mode.
 * @param old_fb The frame buffer currently on the screen.
 * @param old_size The old frame buffer size.
 * @param fb The frame buffer to display to the screen.
 * @param size The frame buffer size.
 */
void uc8253_display(uc8253_refresh_mode refresh_mode, uint8_t *old_fb,
                    uint16_t old_size, uint8_t *fb, uint16_t size);

/**
 * @brief UC8253 Trigger refresh
 *
 * The refresh happens in 3 steps, first powering on the screen, triggering display refresh
 * command, and then powering off the screen.
 *
 */
void uc8253_trigger_refresh();

/**
 * @brief UC8253 Fill Panel
 *
 * The function will fill the panel with specific byte and triggers the auto sequence.
 *
 * @param ramCmd The Sram destination on which this byte will be transfered.
 * @param byte The byte to fill the buffer.
 * @param fb_size The buffer size.
 */
void uc8253_fill_panel(uint8_t ramCmd, uint8_t byte, uint16_t fb_size);

/**
 * @brief UC8253 Load LUTs
 *
 * This function loads the LUT register with custom LUT bytes for VCOM, WW, BW, WB, and BB, this
 * allows for different voltage and weaveforms than the manufacturer's Luts.
 *
 * @note Custom Luts used in this function is taken from the freesdk implementation for Murphy's UC8253 driver.
 */
void uc8253_load_luts(lut_type_t lut_type);

/**
 * @brief UC8253 Auto Sequence
 *
 * This function triggers the auto sequence command which is the built in Display Refresh
 * sequence, this method is considered faster than the trigger refresh function.
 */
void uc8253_auto_sequence();

#endif
