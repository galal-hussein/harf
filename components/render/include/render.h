#ifndef HARF_RENDER_H
#define HARF_RENDER_H

#include "fonts.h"

#include <stdint.h>

/** 
 * @struct render_fb_t
 * @brief Framebuffer struct that holds pixels and buffer info.
 * @var render_fb_t::pixels
 * Member pixels contains the actual pixel buffer that will be rendered.
 * @var render_fb_t::width
 * Member width contains the width info of the framebuffer.
 * @var render_fb_t::height
 * Member height contains the height info of the framebuffer.
 */
typedef struct {
        uint8_t *pixels;
        uint16_t width, height;
} render_fb_t;

/** 
 * @struct render_cursor_t 
 * @brief Pen position struct data.
 * @var render_fb_t::x
 * Member x contains the X coordinates of the pen position.
 * @var render_fb_t::y
 * Member y contains the Y coordinates of the pen position.
 */
typedef struct {
        uint16_t x, y;
} render_cursor_t;

/**
 * @brief Setting (1-bit) pixel to on in window framebuffer.
 *
 * @param The frame buffer struct.
 * @param x The x coordinates of the pixel.
 * @param y The y coordinates of the pixel.
 */
void fb_set_pixel(render_fb_t *fb, uint16_t x, uint16_t y);

/**
 * @brief fb_clear Clearing the framebuffer pixels.
 *
 * @param The frame buffer struct pointer.
 */
void fb_clear(render_fb_t *fb);

/**
 * @brief fb_free Frees the frame buffer struct;
 *
 * @param The frame buffer struct pointer.
 */
void fb_free(render_fb_t *fb);

/**
 * @brief draw_gylph Draw a gylph to the frame buffer at the pen position.
 *
 * @param The frame buffer struct pointer.
 * @param pen The render_cursor_t struct for the pen position.
 * @param m The gylph metrics data.
 * @param bitmap the bitmap data for the gylph.
 */
void draw_gylph(render_fb_t *fb, render_cursor_t *pen, gylph_metrics_t m,
                const uint8_t *bitmap);

void draw_text(render_fb_t *fb, char const *text, render_cursor_t *pen,
               const gylph_font_t *font);

/**
 * @brief render_screen Writes the frame buffer to the screen.
 *
 * @param The frame buffer struct pointer.
 */
void render_screen(render_fb_t *fb);

#endif
