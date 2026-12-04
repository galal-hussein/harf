#ifndef HAL_UC8253
#define HAL_UC8253

#include <stdint.h>

/**
 * @brief UC8253 display initialization sequence, the sequence starts with a quick reset,
 * then sending panel setting command 0x00 along with params, and then CDI command.
 *
 */
void uc8253_init();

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
 * @brief UC8253 display full image with refresh.
 *
 * @param fb The frame buffer to display to the screen.
 * @param size The frame buffer size.
 */
void uc8253_display_full(uint8_t *fb, uint16_t size);
/**
 * @brief UC8253 display full image with refresh.
 *
 * @param old_fb The old frame buffer to display to the screen.
 * @param old_size The old frame buffer size.
 * @param fb The frame buffer to display to the screen.
 * @param size The frame buffer size.
 */
void uc8253_display_fast(uint8_t *old_fb, uint16_t old_size, uint8_t *fb,
                         uint16_t size);

#endif
