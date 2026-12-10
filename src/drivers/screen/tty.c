#include "utils/memory.h"
#include "memory/pmm.h"
#include "memory/mm.h"
#include "tty.h"
#include "psf.h"
#include "framebuffer.h"
#include "utils/klog.h"
#include <stddef.h>

#define FONT_WIDTH 8
#define FONT_HEIGHT 16

struct tty { char *cells; uint32_t cols, rows, row, col; };

static int active = -1;
static int last = -1;

static tty_t ttys[TTY_COUNT];
static tty_id_t console = TTY_LOG;
static bool ready;

static fb_color_t BG_COLOR = FB_BLACK;
static fb_color_t FG_COLOR = FB_WHITE;


void tty_init(void)
{
    if (!fb_is_ready()){
        klog_warn("tty_init called before framebuffer is initialised, nothing will happen");
        return;
    } 
        
    for (int i = 0; i < TTY_COUNT; i++)
    {
        tty_t *t = &ttys[i];
        t->cols = fb_get_width() / FONT_WIDTH;
        t->rows = fb_get_height() / FONT_HEIGHT;

        // TODO: Replace with a heap allocation once memory management is finished, also handle allocation failures
        size_t pages = (t->cols * t->rows + 4095) / 4096;
        t->cells = (char *)HHDM_PHYS_TO_VIRT(pmm_alloc_frames(pages));

        memset(t->cells, ' ', t->cols * t->rows);
    }

    ready = true;
    tty_switch(TTY_LOG);
}

static void draw_cell(tty_t *t, uint32_t r, uint32_t c)
{
    if (active < 0 || t != &ttys[active]) return;

    psf_draw_cell(
        t->cells[r * t->cols + c],
        c * FONT_WIDTH,
        r * FONT_HEIGHT,
        FG_COLOR,
        BG_COLOR,
        1
    );
}

static void redraw(tty_t *t)
{
    if (active < 0 || t != &ttys[active]) return;

    fb_clear_screen(BG_COLOR);

    for (uint32_t r = 0; r < t->rows; r++)
        for (uint32_t c = 0; c < t->cols; c++)
            if (t->cells[r * t->cols + c] != ' ')
                draw_cell(t, r, c);
}

static void newline(tty_t *t)
{
    t->col = 0;

    if (++t->row < t->rows) return;

    t->row = t->rows - 1;

    memmove(
        t->cells,
        t->cells + t->cols,
        (t->rows - 1) * t->cols
    );

    memset(t->cells + (t->rows - 1) * t->cols, ' ', t->cols);

    if (active >= 0 && t == &ttys[active])
        redraw(t);
}

static void put(tty_t *t, char c)
{
    t->cells[t->row * t->cols + t->col] = c;

    if (active >= 0 && t == &ttys[active])
        draw_cell(t, t->row, t->col);
}

static void put_char(tty_t *t, char c)
{
    if (!t) return;

    if (c == '\n') { newline(t); return; }
    if (c == '\r') { t->col = 0; return; }
    if (c == '\b') { if (t->col) { t->col--; put(t, ' '); } return; }

    if (c == '\t')
    {
        t->col = (t->col + 8) & ~7u;
        if (t->col >= t->cols) newline(t);
        return;
    }

    if (c < ' ' || c > '~') return;

    put(t, c);

    if (++t->col >= t->cols)
        newline(t);
}

void tty_putc(tty_id_t id, char c)
{
    if (!ready || id >= TTY_COUNT || id < 0) return;
    put_char(&ttys[id], c);
}

void tty_release(void)
{
    if (active >= 0)
        last = active;

    active = -1;
}

void tty_switch(tty_id_t id)
{
    if (!ready || !fb_is_ready() || id >= TTY_COUNT || id < 0) return;

    if (active >= 0)
        last = active;

    active = id;

    fb_clear_screen(BG_COLOR);
    redraw(&ttys[id]);
}

void tty_resume(void)
{
    if (last >= 0 && last < TTY_COUNT)
        tty_switch((tty_id_t)last);
    else
        tty_switch(TTY_LOG);
}

void tty_set_console(tty_id_t id)
{
    if (id >= TTY_COUNT || id < 0) return;
    console = id;
}
void tty_console_putc(char c)
{
    tty_putc(console, c);
}

void tty_clear(tty_id_t id)
{
    if (!ready) return;
    if (id >= TTY_COUNT) return;
    if (id < 0) return;

    tty_t *tty = &ttys[id];
    tty->col = 0;
    tty->row = 0;
    memset(tty->cells, ' ', tty->rows * tty->cols);
    if (active >= 0 && tty == &ttys[active])
        redraw(tty);
}

void tty_panic()
{
    BG_COLOR = (fb_color_t){255,0,0};
    active = TTY_LOG;
    redraw(&ttys[TTY_LOG]);
}
