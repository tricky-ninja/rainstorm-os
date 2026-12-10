#pragma once

typedef enum { TTY_LOG, TTY_1, TTY_2, TTY_3, TTY_COUNT } tty_id_t;

// tty.h
typedef struct tty tty_t;

void tty_init(void);

void   tty_putc(tty_id_t id, char c);
void   tty_clear(tty_id_t id);
void   tty_switch(tty_id_t id);   // make visible, redraw from cells
void tty_release(void);
void tty_resume(void);
void tty_set_console(tty_id_t id);  
void tty_console_putc(char c);
void tty_panic();