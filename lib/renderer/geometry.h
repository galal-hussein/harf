#include "renderer.h"

#include <stdint.h>

#define G_MIN(a, b)                                                            \
        ({                                                                     \
                __typeof__(a) _a = (a);                                        \
                __typeof__(b) _b = (b);                                        \
                _a < _b ? _a : _b;                                             \
        })

#define TOP_LEFT_ARC 0x1
#define TOP_RIGHT_ARC 0x2
#define BOTTOM_RIGHT_ARC 0x4
#define BOTTOM_LEFT_ARC 0x8

/**
 * @brief draw_line Draws a vertical or horizontal line to the frame buffer
 * between (x0,y0) to (x1,y1).
 *
 * @param renderer The renderer_t struct pointer.
 * @param x0 The X coordinates of the start point of the line.
 * @param y0 The Y coordinates of the start point of the line.
 * @param x1 The X coordinates of the end point of the line.
 * @param y1 The Y coordinates of the end point of the line.
 */
void draw_line(renderer_t *renderer, uint16_t x0, uint16_t y0, uint16_t x1,
               uint16_t y1);

/**
 * @brief draw_rectangle Draws a rectangle at a specific coordinates.
 * 
 * @param renderer The renderer_t struct pointer.
 * @param x The X coordinates of the origin point of the rectangle.
 * @param y The Y coordinates of the origin point of the rectangle.
 * @param l The length of the rectangle.
 * @param h The height of the rectangle.
 */
void draw_rectangle(renderer_t *renderer, uint16_t x, uint16_t y, uint16_t l,
                    uint16_t h);

/**
 * @brief draw_round_rectangle Draws a rectangle at a specific coordinates with rounded corners.
 *
 * @param renderer The renderer_t struct pointer.
 * @param x The X coordinates of the origin point of the rectangle.
 * @param y The Y coordinates of the origin point of the rectangle.
 * @param l The length of the rectangle.
 * @param h The height of the rectangle.
 * @param r The radius of the rounded corner.
 */
void draw_round_rectangle(renderer_t *renderer, uint16_t x, uint16_t y,
                          uint16_t l, uint16_t h, uint16_t r);
/**
 * @brief draw_filled_rectangle Draws a rectangle at a specific coordinates with filled pixels.
 * 
 * @param renderer The renderer_t struct pointer.
 * @param x The X coordinates of the origin point of the rectangle.
 * @param y The Y coordinates of the origin point of the rectangle.
 * @param l The length of the rectangle.
 * @param h The height of the rectangle.
 */
void draw_filled_rectangle(renderer_t *renderer, uint16_t x, uint16_t y,
                           uint16_t l, uint16_t h);

/**
 * @brief draw_circle Draws a quarter of a circle from specific center point using midpoint algorithm.
 *
 * @param renderer The renderer_t struct pointer.
 * @param cx The X coordinates of the center point of the circle.
 * @param cy The Y coordinates of the center point of the circle.
 * @param r The radius of the circle.
 * @param cornerName The bitmask representing the corner to draw.
 */
void draw_circle(renderer_t *renderer, uint16_t cx, uint16_t cy, int16_t r,
                 uint8_t cornername);
