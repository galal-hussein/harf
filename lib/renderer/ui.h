#include "renderer.h"

#include <stdint.h>

/**
 * @brief draw_header Draws the header line from from the top margin.
 *
 * @param renderer The renderer_t struct pointer.
 * @param top_margin The distance from the top of the display to the header line.
 * @param thickness The thickness of the header line, this value can be zero.
 *
 * TODO: Adding UI elements like battery/logo/etc.
 */
void draw_header(renderer_t *renderer, uint16_t top_margin, uint16_t thickness);

/**
 * @brief draw_footer Draws the footer line from from the bottom margin.
 *
 * @param renderer The renderer_t struct pointer.
 * @param bottom_margin The distance from the bottom of the display to the footer line.
 * @param thickness The thickness of the header line, this value can be zero.
 *
 * TODO: Adding UI elements like battery/logo/etc.
 */
void draw_footer(renderer_t *renderer, uint16_t bottom_margin,
                 uint16_t thickness);
