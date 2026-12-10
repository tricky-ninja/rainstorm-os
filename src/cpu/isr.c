#include "isr.h"
#include "utils/klog.h"
#include "utils/kprintf.h"

static isr_handler_fn isr_handlers[256];

static const char *const exceptions[] = {
    "Divide by zero error",
    "Debug",
    "Non-maskable Interrupt",
    "Breakpoint",
    "Overflow",
    "Bound Range Exceeded",
    "Invalid Opcode",
    "Device Not Available",
    "Double Fault",
    "Coprocessor Segment Overrun",
    "Invalid TSS",
    "Segment Not Present",
    "Stack-Segment Fault",
    "General Protection Fault",
    "Page Fault",
    "",
    "x87 Floating-Point Exception",
    "Alignment Check",
    "Machine Check",
    "SIMD Floating-Point Exception",
    "Virtualization Exception",
    "Control Protection Exception ",
    "",
    "",
    "",
    "",
    "",
    "",
    "Hypervisor Injection Exception",
    "VMM Communication Exception",
    "Security Exception",
    ""};

void isr_handler(Registers *regs)
{
        uint8_t int_num = (uint8_t)regs->interrupt_num;

        if (isr_handlers[int_num] != NULL)
                isr_handlers[int_num](regs);

        else if (int_num >= 0x20)
        {
                klog_warn("Unhandled Interrupt: %d", int_num);
                return;
        }

        else
        {
                // TODO: print more details on panic log
                panic("Unhandled exception: 0x%llx (%s)", regs->interrupt_num, exceptions[regs->interrupt_num]);
        }

        klog_debug("interrupt received %llu", regs->interrupt_num);
}


void isr_register_handler(uint8_t isr, isr_handler_fn handler)
{
    isr_handlers[isr] = handler;
}