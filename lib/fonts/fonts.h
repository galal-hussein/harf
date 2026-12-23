#ifndef HARF_FONTS_H
#define HARF_FONTS_H

#include <stdint.h>

typedef enum : uint8_t {
        REGULAR_STYLE,
        BOLD_STYLE,
        ITALICS_STYLE,
        BOLD_ITALIC_STYLE,
} gylph_font_style_t;

/**
 * @struct gylph_metrics_t
 * @brief Metrics for each gylph in the font.
 * @var gylph_metrics_t::bitmap_offset
 * Member bitmap_offset contains the offset byte in the bitmap that represents the gylph.
 * @var gylph_metrics_t::width
 * Member width contains the glyph's horizontal extent.
 * @var gylph_metrics_t::height
 * Member height contains the glyph's vertical extent.
 * @var gylph_metrics_t::cursor_advance
 * Member cursor_advance contains the X advance from the pen position.
 * @var gylph_metrics_t::bearing_x
 * Member bearing_x contains the horizontal distance from the current pen position to the glyph's
 * left bbox edge.
 * @var gylph_metrics_t::bearing_y
 * Member bearing_x contains the vertical distance from the baseline to the top of the glyph's bbox.
 */
typedef struct {
        uint16_t bitmap_offset;
        uint8_t width, height, advance_x;
        int8_t bearing_x, bearing_y;
} gylph_metrics_t;

/**
 * @struct gylph_font_t
 * @brief Font's Gylph bitmap and metrics.
 * @var gylph_font_t::bitmap
 * Member bitmap contains the bitmap array of the font's gylphs.
 * @var gylph_font_t::metrics
 * Member metrics contains the gylph_metrics_t data for the font's gylphs.
 * @var gylph_font_t::start
 * Member start contains the ASCII code of the first gylph in the font.
 * @var gylph_font_t::end
 * Member end contains the ASCII code of the last gylph in the font.
 * @var gylph_font_t::advance_y
 * Member end contains the vertical distance to decrement the pen position after a glyph has been
 * rendered.
 * @var gylph_font_t::ascent
 * Member ascent contains the pixels above the baseline reached by the tallest glyph in the font.
 * @var gylph_font_t::descent
 * Member descent contains the pixels below the baseline reached by the lowest glyph in the font.
 */
typedef struct {
        const uint8_t *bitmap;
        const gylph_metrics_t *metrics;
        uint16_t start, end;
        uint16_t advance_y;
        uint8_t ascent, descent;
} gylph_font_t;

/**
 * @struct gylph_font_family_t
 * @brief The variant styles of a single font at a single size.
 * @var gylph_font_family_t::regular
 * Member bitmap contains the gylph_font_t data with regular style.
 * @var gylph_font_family_t::bold
 * Member bitmap contains the gylph_font_t data with bold style.
 * @var gylph_font_family_t::italic
 * Member bitmap contains the gylph_font_t data with italic style.
 * @var gylph_font_family_t::bold
 * Member bitmap contains the gylph_font_t data with bold italic style.
 */
typedef struct {
        const gylph_font_t *regular;
        const gylph_font_t *bold;
        const gylph_font_t *italic;
        const gylph_font_t *bold_italic;
} gylph_font_family_t;

/**
 * NotoSans font family 8pt
 */
extern const gylph_font_family_t noto_sans_8pt;
extern const gylph_font_t noto_sans_regular_8pt;
extern const gylph_font_t noto_sans_bold_8pt;
extern const gylph_font_t noto_sans_italic_8pt;
extern const gylph_font_t noto_sans_bold_italic_8pt;

/**
 * NotoSans font family 10pt
 */
extern const gylph_font_family_t noto_sans_10pt;
extern const gylph_font_t noto_sans_regular_10pt;
extern const gylph_font_t noto_sans_bold_10pt;
extern const gylph_font_t noto_sans_italic_10pt;
extern const gylph_font_t noto_sans_bold_italic_10pt;

/**
 * NotoSans font family 12pt
 */
extern const gylph_font_family_t noto_sans_12pt;
extern const gylph_font_t noto_sans_regular_12pt;
extern const gylph_font_t noto_sans_bold_12pt;
extern const gylph_font_t noto_sans_italic_12pt;
extern const gylph_font_t noto_sans_bold_italic_12pt;

/**
 * NotoSans font family 14pt
 */
extern const gylph_font_family_t noto_sans_14pt;
extern const gylph_font_t noto_sans_regular_14pt;
extern const gylph_font_t noto_sans_bold_14pt;
extern const gylph_font_t noto_sans_italic_14pt;
extern const gylph_font_t noto_sans_bold_italic_14pt;

/**
 * NotoSans font family 16pt
 */
extern const gylph_font_family_t noto_sans_16pt;
extern const gylph_font_t noto_sans_regular_16pt;
extern const gylph_font_t noto_sans_bold_16pt;
extern const gylph_font_t noto_sans_italic_16pt;
extern const gylph_font_t noto_sans_bold_italic_16pt;

#endif
