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
 */
typedef struct {
        uint8_t *pixels;
        uint16_t width, height;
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
        gylph_font_family_t *active_font;
} renderer_t;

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

#endif
