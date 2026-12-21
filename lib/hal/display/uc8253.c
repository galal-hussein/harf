#include "uc8253.h"

#include "bus.h"

#include <esp_log.h>
#include <esp_timer.h>
#include <stdint.h>
#include <string.h>

static constexpr char HARF_LOG_TAG[] = "harf_log_uc8253_display";

void uc8253_init(uc8253_refresh_mode refresh_mode) {
        bus_reset();

        ESP_LOGD(HARF_LOG_TAG, "Init the uc8253 display: display settings, "
                               "vcom data interval and vcom_dc");
        // RES[1:0] = b11, REG[0] = b1 (LUT from Reg), KW/R[0]= b1 (BW)
        // This means we need to load LUT manually.
        bus_cmd_data(CMD_PANEL_SETTINGS, (uint8_t[1]){0xF7}, 1);
        bus_cmd_data(CMD_VCOM_DATA_INTERVAL, (uint8_t[1]){0xC7}, 1);
        bus_cmd_data(CMD_VCOM_DC, (uint8_t[1]){0x0f}, 1);

        lut_type_t lut_type = FAST_LUT;
        if (refresh_mode == FULL_REFRESH) {
                lut_type = DEFAULT_LUT;
        }
        uc8253_load_luts(lut_type);
}

void uc8253_deep_sleep() {
        ESP_LOGD(HARF_LOG_TAG, "Entering deep sleep");
        bus_cmd(CMD_POWER_OFF);
        bus_wait_busy("DEEP_SLEEP");
        bus_cmd_data(CMD_DEEP_SLEEP, (uint8_t[1]){0xA5}, 1);
}

void uc8253_quick_clear_refresh_mode() {
        ESP_LOGD(HARF_LOG_TAG, "Quick clear refresh mode");
        bus_cmd_data(CMD_CASCADE_SETTINGS, (uint8_t[1]){0x02}, 1);
        bus_cmd_data(CMD_FORCE_TEMP_SET, (uint8_t[1]){0x5A}, 1);
        bus_wait_busy("FORCE_TEMP");
}

void uc8253_display(uc8253_refresh_mode refresh_mode, uint8_t *old_fb,
                    uint16_t old_size, uint8_t *fb, uint16_t size) {
        switch (refresh_mode) {
                case FULL_REFRESH:
                        ESP_LOGD(HARF_LOG_TAG,
                                 "Displaying fb in full refresh mode");
                        break;
                case FAST_REFRESH:
                        ESP_LOGD(HARF_LOG_TAG,
                                 "Displaying fb in fast refresh mode");
                        break;
        }

        uc8253_init(refresh_mode);

        ESP_LOGD(HARF_LOG_TAG, "Sending pixels to DTM_1 (OLD)");
        bus_cmd(CMD_DATA_TRANSMISSION_1);
        bus_data(old_fb, old_size);
        bus_wait_busy("DIS_DTM_1");

        ESP_LOGD(HARF_LOG_TAG, "Sending pixels to DTM_2 (NEW)");
        bus_cmd(CMD_DATA_TRANSMISSION_2);
        bus_data(fb, size);
        bus_wait_busy("DIS_DTM_2");

        uc8253_trigger_refresh();
}

void uc8253_trigger_refresh() {
        ESP_LOGD(HARF_LOG_TAG, "Triggering refresh");
        ESP_LOGD(HARF_LOG_TAG, "Power On P_ON");
        bus_cmd(CMD_POWER_ON);
        bus_delay_ms(20);
        bus_wait_busy("DRF_P_ON");

        ESP_LOGD(HARF_LOG_TAG, "Display Refresh DRF");
        bus_cmd(CMD_DISPLAY_REFRESH);
        bus_delay_ms(20);
        bus_wait_busy("DRF_REF");

        ESP_LOGD(HARF_LOG_TAG, "Power On P_OFF");
        bus_cmd(CMD_POWER_OFF);
        bus_delay_ms(10);
        bus_wait_busy("DRF_P_OFF");
}

void uc8253_fill_panel(uint8_t ramCmd, uint8_t byte, uint16_t fb_size) {
        uint8_t fb[fb_size];
        memset(fb, byte, fb_size);

        bus_cmd(ramCmd);
        bus_data(fb, fb_size);

        bus_wait_busy("FILL_PANEL");
        uc8253_auto_sequence();
        bus_delay_ms(10);
}

void uc8253_load_luts(lut_type_t lut_type) {
        switch (lut_type) {
                case DEFAULT_LUT:
                        ESP_LOGD(HARF_LOG_TAG, "Loading Full LUTs");
                        bus_cmd_data(CMD_LUT_VCOM, UC2583_LUT_VCOM_DEFAULT,
                                     UC2583_LUT_LEN_VCOM);
                        bus_cmd_data(CMD_LUT_WW, UC2583_LUT_WW_DEFAULT,
                                     UC2583_LUT_LEN_WW);
                        bus_cmd_data(CMD_LUT_WB, UC2583_LUT_WB_DEFAULT,
                                     UC2583_LUT_LEN_WB);
                        bus_cmd_data(CMD_LUT_BW, UC2583_LUT_BW_DEFAULT,
                                     UC2583_LUT_LEN_BW);
                        bus_cmd_data(CMD_LUT_BB, UC2583_LUT_BB_DEFAULT,
                                     UC2583_LUT_LEN_BB);
                        break;
                case FAST_LUT:
                        ESP_LOGD(HARF_LOG_TAG, "Loading Fast LUTs");
                        bus_cmd_data(CMD_LUT_VCOM, UC2583_LUT_VCOM_FAST,
                                     UC2583_LUT_LEN_VCOM);
                        bus_cmd_data(CMD_LUT_WW, UC2583_LUT_WW_FAST,
                                     UC2583_LUT_LEN_WW);
                        bus_cmd_data(CMD_LUT_WB, UC2583_LUT_WB_FAST,
                                     UC2583_LUT_LEN_WB);
                        bus_cmd_data(CMD_LUT_BW, UC2583_LUT_BW_FAST,
                                     UC2583_LUT_LEN_BW);
                        bus_cmd_data(CMD_LUT_BB, UC2583_LUT_BB_FAST,
                                     UC2583_LUT_LEN_BB);
                        break;
        }
}

void uc8253_auto_sequence() {
        ESP_LOGD(HARF_LOG_TAG, "Display Auto Sequence");
        bus_cmd_data(CMD_AUTO_SEQUENCE, (uint8_t[1]){0xA5}, 1);
        bus_wait_busy("DRF_AUTO_SEQ");
}
