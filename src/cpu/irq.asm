section .text

global _irq_save
global _irq_restore

; uint64_t _irq_save(void)
_irq_save:
    pushfq
    cli
    pop rax
    ret

; void _irq_restore(uint64_t flags)
_irq_restore:
    push rdi
    popfq   ; pop flags into RFLAGS, so that the previous state of interupts is restored (nested calls can work)
    ret