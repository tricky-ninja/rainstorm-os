#include "klog.h"
#include "drivers/serial/serial.h"
#include "kprintf.h"
#include "drivers/screen/tty.h"
#include "drivers/screen/framebuffer.h"

static const char *const log_labels[] = {
    [klog_level_debug] = "[debug]: ",
    [klog_level_info] = "[info]: ",
    [klog_level_warn] = "[warn]: ",
    [klog_level_error] = "[ERROR]: "};

static klog_level current_level = klog_level_info;

static void log_out(char ch, void *arg)
{
    (void)arg;
    tty_putc(TTY_LOG, ch);
    serial_write(ch, NULL);
}

void klog_set_level(klog_level level)
{
    current_level = level;
}

void panic(const char *string, ...)
{
    asm volatile("cli");

    if (fb_is_ready())
    {
        fb_clear_screen((fb_color_t){255,0,0});
        tty_panic();
        tty_set_console(TTY_LOG);
    }

    kprintf_ext(log_out, NULL, "\n\n----!!KERNEL PANIC!!----\n");

    va_list args;
    va_start(args, string);
    kvprintf_ext(log_out, NULL, string, args);
    va_end(args);
    kprintf_ext(log_out, NULL, "\nBye from RainstormOS (X_X)");

    for (;;)
    {
        asm volatile("cli");
        asm volatile("hlt");
    };
}

void klogf(klog_level level, const char *string, ...)
{

    if (level > klog_level_error)
        return;
    if (level < current_level)
        return;

    va_list args;
    va_start(args, string);

    kprintf_ext(log_out, NULL, log_labels[level]);
    kvprintf_ext(log_out, NULL, string, args);
    kprintf_ext(log_out, NULL, "\n");
    va_end(args);
}