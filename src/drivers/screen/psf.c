#include "psf.h"
#include "utils/klog.h"


void psf_verify_font()
{
    psf1_header_t *font = (psf1_header_t*)&font_start;
    if (font->magic != PSF1_MAGIC) panic("Unknown font format, magic=0x%p", font->magic);
    klog_info("Font verified as psf1");
}

static void draw_glyph(unsigned char ch, uint32_t x, uint32_t y,
                       fb_color_t fg, fb_color_t bg, bool opaque, uint8_t scale)
{
    psf1_header_t *font = (psf1_header_t *)&font_start;

    uint32_t num_glyphs = (font->mode & 1) ? 512 : 256;
    if (ch >= num_glyphs) return;

    uint8_t *glyph = (uint8_t *)font + sizeof(psf1_header_t) + ch * font->charsize;

    for (uint32_t row = 0; row < font->charsize; row++)
    {
        uint8_t bits = glyph[row];
        for (uint32_t col = 0; col < 8; col++)
        {
            bool set = bits & (0x80 >> col);
            if (!set && !opaque) continue;      // transparent mode skips background pixels

            fb_color_t c = set ? fg : bg;
            for (uint32_t dy = 0; dy < scale; dy++)
                for (uint32_t dx = 0; dx < scale; dx++)
                    fb_plot_pixel(x + col * scale + dx, y + row * scale + dy, c);
        }
    }
}

void psf_draw_char(unsigned char ch, uint32_t x, uint32_t y, fb_color_t color, uint8_t scale)
{
    draw_glyph(ch, x, y, color, (fb_color_t){0, 0, 0}, false, scale);
}

void psf_draw_cell(unsigned char ch, uint32_t x, uint32_t y,fb_color_t fg, fb_color_t bg, uint8_t scale)
{
    draw_glyph(ch, x, y, fg, bg, true, scale);
}