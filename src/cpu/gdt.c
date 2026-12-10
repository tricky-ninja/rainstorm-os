#include "gdt.h"
#include "utils/klog.h"
#include "utils/memory.h"

#define GDT_ENTRIES_COUNT 5

struct gdt_entries
{
    gdt_entry_t gdt[GDT_ENTRIES_COUNT];
    tss_entry_t tss;
} __attribute__((packed));

static struct gdt_entries gdt_entries;
static gdt_ptr_t gdt_ptr;
tss_t tss;

void _gdt_flush(gdt_ptr_t *gdtptr);
void _tss_load(uint16_t tss_offset);

static void gdt_set_entry(uint16_t num, uint32_t base, uint32_t limit, uint8_t access, uint8_t flags)
{
    gdt_entries.gdt[num].base_low    = (base & 0xFFFF);
    gdt_entries.gdt[num].base_middle = (base >> 16) & 0xFF;
    gdt_entries.gdt[num].base_high   = (base >> 24) & 0xFF;

    gdt_entries.gdt[num].limit_low   = (limit & 0xFFFF);
    gdt_entries.gdt[num].granularity = ((limit >> 16) & 0x0F) | (flags & 0xF0);

    gdt_entries.gdt[num].access_byte      = access;
}

static void gdt_set_tss()
{
    uint64_t base = (uint64_t)&tss;
    uint32_t limit = sizeof(tss) - 1;

    gdt_entries.tss.base_low = (base & 0xFFFF);
    gdt_entries.tss.base_mid = (base >> 16) & 0xFF;
    gdt_entries.tss.base_high = (base >> 24) & 0xFF;
    gdt_entries.tss.base_upper32 = base >> 32;

    gdt_entries.tss.limit_low = (limit & 0xFFFF);
    gdt_entries.tss.granularity = (limit >> 16) & 0x0F;     // flags = 0

    gdt_entries.tss.access_byte = 0x89;
}


void gdt_init()
{
    gdt_ptr.size    = sizeof(gdt_entries) - 1;   // it is an index of the last element
    gdt_ptr.address = (gdt_entry_t*)&gdt_entries;

    memset(&tss, 0, sizeof(tss));
    tss.iopb_offset = sizeof(tss); // For now i dont plan on using this (I want all usermode io operations to happen via syscalls). This can be set to a value outside of the tss discriptor limit, to ensure the cpu ignores it

    gdt_set_entry(0, 0, 0,       0,    0   );  // null
    gdt_set_entry(1, 0, 0xFFFFF, 0x9A, 0xA0);  // kernel code
    gdt_set_entry(2, 0, 0xFFFFF, 0x92, 0xC0);  // kernel data
    gdt_set_entry(4, 0, 0xFFFFF, 0xFA, 0xA0);  // user code
    gdt_set_entry(3, 0, 0xFFFFF, 0xF2, 0xC0);  // user data
    gdt_set_tss();      // tss discriptor

    klog_debug("GDT address: 0x%llx  size: %u", gdt_ptr.address, gdt_ptr.size);

    _gdt_flush(&gdt_ptr);
    _tss_load(0x28);    // 0x28 = 6th entry in the gdt
}