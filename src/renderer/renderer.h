#ifndef HARF_RENDERER_H
#define HARF_RENDERER_H

#include <stdint.h>

#include "fonts/fonts.h"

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

#endif
