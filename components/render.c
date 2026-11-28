#include "render.h"

#include "fonts.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define WEACT_3_7_EPAPER_MODULE_WIDTH 416
#define WEACT_3_7_EPAPER_MODULE_HEIGHT 240

int main() {
        render_cursor_t *pen = malloc(sizeof(render_cursor_t));
        pen->x = 10;
        pen->y = 24;

        render_fb_t *fb = malloc(sizeof(render_fb_t));
        fb->pixels = calloc(WEACT_3_7_EPAPER_MODULE_WIDTH / 8 *
                                WEACT_3_7_EPAPER_MODULE_HEIGHT,
                            sizeof(uint8_t));
        fb->height = WEACT_3_7_EPAPER_MODULE_HEIGHT;
        fb->width = WEACT_3_7_EPAPER_MODULE_WIDTH;

        char hello_world[] =
            "hello world, my name is hussein galal abdelaziz ahmed sayed";

        draw_text(fb, hello_world, pen, &noto_sans_regular_12pt);
        render_screen(fb);

        fb_free(fb);
        return 0;
}

//int main() {
//
//        // lets test one character into framebuffer, example H
//        //
//        // cursor x is the penpoint, and we will assume padding of 10 pixels
//        // in real rendering we will consider a specific padding for the menus
//        // and for the epubs
//        uint16_t cursor_x = 10;
//        // baseline_y is also assumed, its the imaginary line where the font will reside
//        uint16_t baeline_y = 24;
//
//        // first we will get the H metrics
//        uint16_t h_metrics_index = 'H' - noto_sans_regular_12pt.start;
//        bitmap_gylph_metrics h_metrics =
//            noto_sans_regular_12pt_metrics[h_metrics_index];
//
//        printf("metrics offset %d width %d height %d \n",
//               h_metrics.bitmap_offset, h_metrics.width, h_metrics.height);
//        // then we will get the start point of the bbox
//        int start_x = cursor_x + h_metrics.bearing_x;
//        // bearing y in the converting tool is a negative value
//        int start_y = baeline_y + h_metrics.bearing_y;
//
//        printf("start_x %d and start_y %d\n", start_x, start_y);
//
//        // now we loop over the width and height (row, col) and for each we fill
//        // the framebuffer
//        uint8_t framebuffer[240][52] = {0};
//        for (uint8_t row = 0; row < h_metrics.height; row++) {
//                for (uint8_t col = 0; col < h_metrics.width; col++) {
//                        uint16_t screen_x = start_x + col;
//                        uint16_t screen_y = start_y + row;
//
//                        // for each (row, col):
//                        // 1- we get the byte_index
//                        // 2- then we get the bit index
//                        uint16_t bit_index = (row * h_metrics.width) + col;
//                        uint16_t byte_index =
//                            h_metrics.bitmap_offset + (bit_index / 8);
//                        uint8_t source_bit = bit_index % 8;
//
//                        // the row is unchanged
//                        uint16_t fb_row = screen_y;
//                        // the coloumn however since we have 54 byte == 416 for the screen
//                        // we need to check each byte exactly, so for example if screen x is 13
//                        // we divide by 8 so its the second byte (index 1)
//                        uint16_t fb_col = screen_x / 8;
//                        // we also need to get the exact bit position of that pixel in the second byte
//                        uint16_t fb_col_bit_pos = screen_x % 8;
//
//                        uint8_t bit_mask = 0x80 >> fb_col_bit_pos;
//
//                        if (noto_sans_regular_12pt_bitmap[byte_index] &
//                            (0x80 >> source_bit)) {
//                                framebuffer[fb_row][fb_col] =
//                                    bit_mask | framebuffer[fb_row][fb_col];
//                        }
//                }
//        }
//
//        FILE *fptr;
//
//        // Open a file in writing mode
//        fptr = fopen("ereader.pbm", "wb");
//
//        fprintf(fptr, "P4\n416 240\n");
//        fwrite(framebuffer, 1, sizeof(framebuffer), fptr);
//
//        // Write some text to the file
//
//        // Close the file
//        fclose(fptr);
//        return 0;
//}
