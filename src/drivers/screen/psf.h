#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "framebuffer.h"

#define PSF1_MAGIC 0x0436


typedef struct {
    uint16_t magic;
    uint8_t mode;
    uint8_t charsize;   // height
} psf1_header_t;

extern unsigned char font_start[];
extern unsigned char font_end;

void psf_verify_font();
void psf_draw_char(unsigned char ch, uint32_t x, uint32_t y, fb_color_t color, uint8_t scale);
void psf_draw_cell(unsigned char ch, uint32_t x, uint32_t y,fb_color_t fg, fb_color_t bg, uint8_t scale);