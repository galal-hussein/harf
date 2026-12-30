#ifndef HARF_RENDERER_H
#define HARF_RENDERER_H

#include "fonts.h"

#include <stddef.h>
#include <stdint.h>

#define SPACE_CHAR_CODE 32

#define RENDERER_CURSOR_X_INIT 10
#define RENDERER_CURSOR_Y_INIT 24

typedef enum : uint8_t {
        ROTATION_0,
        ROTATION_90,
        ROTATION_180,
        ROTATION_270,
} fb_screen_rotation;

/** 
 * @struct renderer_fb_t
 * @brief Framebuffer struct that holds pixels and buffer info.
 * @var renderer_fb_t::pixels
 * Member pixels contains the actual pixel buffer that will be rendered.
 * @var renderer_fb_t::width
 * Member width contains the width info of the framebuffer.
 * @var renderer_fb_t::height
 * Member height contains the height info of the framebuffer.
 * @var renderer_fb_t::buffer_size
 * Member buffer_size contains the size of the framebuffer.
 * @var renderer_fb_t::rotation
 * Member rotation contains the orientation of the buffer display.
 */
typedef struct {
        uint8_t *pixels;
        uint16_t width, height;
        uint16_t buffer_size;
        fb_screen_rotation rotation;
} renderer_fb_t;

/** 
 * @struct renderer_t
 * @brief Framebuffer struct that holds pixels and buffer info.
 * @var renderer_fb_t::pixels
 * Member pixels contains the actual pixel buffer that will be rendered.
 * @var renderer_fb_t::width
 * Member width contains the width info of the framebuffer.
 * @var renderer_fb_t::height
 * Member height contains the height info of the framebuffer.
 */
typedef struct {
        renderer_fb_t *fb;
        bool inverted;
} renderer_t;

/**
 * @brief fb_set_pixel Sets an individual pixel in the framebuffer.
 *
 * @param renderer The renderer_t struct pointer.
 * @param inverted Set pixel to 0 if true.
 * @param x The X coordinates of the pixel.
 * @param y The Y coordinates of the pixel.
 */
void fb_set_pixel(renderer_fb_t *fb, bool inverted, uint16_t x, uint16_t y);

/**
 * @brief renderer_free Frees the renderer struct;
 *
 * @param renderer The Renderer struct pointer.
 */
void renderer_free(renderer_t *renderer);

/**
 * @brief text_width Returns the sum of all the widths of all gylphs included in a certain text.
 *
 * @param text The text literal where the width will be calculated.
 * @param font The font used for calculating each gylph width.
 *
 * @return The text width.
 */
uint16_t text_width(char const *text, const gylph_font_t *font);

/**
 * @brief draw_text Draws a supplied text to the frame buffer at the pen position.
 *
 * @param renderer The renderer_t struct pointer.
 * @param text The text that will be drawn.
 * @param font The gylph font to display.
 * @param x The X coordinates of the starting point of the text.
 * @param y The Y coordinates of the starting point of the text.
 */
void draw_text(renderer_t *renderer, uint16_t x, uint16_t y, char const *text,
               const gylph_font_t *font);

/**
 * @brief draw_text Draws a supplied text with size to the frame buffer at the pen position.
 *
 * @param renderer The renderer_t struct pointer.
 * @param text The text that will be drawn.
 * @param font The gylph font to display.
 * @param x The X coordinates of the starting point of the text.
 * @param y The Y coordinates of the starting point of the text.
 * @param size The size of the text that will be rendered.
 */
void draw_ntext(renderer_t *renderer, uint16_t x, uint16_t y, char const *text,
                const gylph_font_t *font, uint16_t size);

/**
 * @brief draw_bmp Draws a supplied bitmap directly to the framebuffer.
 *
 * @param renderer The renderer_t struct pointer.
 * @param bmp The bitmap to draw.
 * @param x The X coordinates of the starting point of the draw.
 * @param y The Y coordinates of the starting point of the draw.
 * @param w The width of the bmp.
 * @param h The height of the bmp.
 */
void draw_bmp(renderer_t *renderer, const uint8_t *bmp, uint16_t x, uint16_t y,
              uint8_t w, uint8_t h);

/**
 * @brief render_screen Writes the frame buffer to the screen.
 *
 * @param renderer The renderer_t struct pointer.
 */
void render_screen(renderer_t *renderer);

/**
 * @brief clear_buffer Clears all data buffer.
 *
 * @param renderer The renderer_t struct pointer.
 */
void clear_buffer(renderer_t *renderer);

/**
 * @brief get_display_width Gets the width of the display based on the orientation.
 *
 * @param renderer The renderer_t struct pointer.
 *
 * @return The display width.
 */
uint16_t get_display_width(renderer_t *renderer);

/**
 * @brief get_display_height Gets the height of the display based on the orientation.
 *
 * @param renderer The renderer_t struct pointer.
 *
 * @return The display height.
 */
uint16_t get_display_height(renderer_t *renderer);

/**
 * @brief get_display_orientation Gets the orientation of the display.
 *
 * @param renderer The renderer_t struct pointer.
 *
 * @return The display orientation.
 */
fb_screen_rotation get_display_orientation(renderer_t *renderer);

/**
 * @brief invert_screen Inverts each pixel in the framebuffer.
 *
 * @param renderer The renderer_t struct pointer.
 */
void invert_screen(renderer_t *renderer);

#endif
