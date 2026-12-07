#ifndef HARF_RENDERER_H
#define HARF_RENDERER_H

#include "fonts.h"

#include <stdint.h>

#define SPACE_CHAR_CODE 32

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
 * @struct renderer_cursor_t 
 * @brief Pen position struct data.
 * @var renderer_fb_t::x
 * Member x contains the X coordinates of the pen position.
 * @var renderer_fb_t::y
 * Member y contains the Y coordinates of the pen position.
 */
typedef struct {
        uint16_t x, y;
} renderer_cursor_t;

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
        renderer_cursor_t *cursor;
        const gylph_font_family_t *active_font;
} renderer_t;

/**
 * @brief fb_set_pixel Sets an individual pixel in the framebuffer.
 *
 * @param renderer The renderer_t struct pointer.
 * @param x The X coordinates of the pixel.
 * @param y The Y coordinates of the pixel.
 */
void fb_set_pixel(renderer_fb_t *fb, uint16_t x, uint16_t y);

/**
 * @brief renderer_free Frees the renderer struct;
 *
 * @param renderer The Renderer struct pointer.
 */
void renderer_free(renderer_t *renderer);

/**
 * @brief draw_text Draws a supplied text to the frame buffer at the pen position.
 *
 * @param renderer The renderer_t struct pointer.
 * @param text The text that will be drawn.
 */
void draw_text(renderer_t *renderer, char const *text);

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
 */
uint16_t get_display_width(renderer_t *renderer);

/**
 * @brief get_display_height Gets the height of the display based on the orientation.
 *
 * @param renderer The renderer_t struct pointer.
 */
uint16_t get_display_height(renderer_t *renderer);

#endif
