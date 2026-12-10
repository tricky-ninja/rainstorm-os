BITS 64

global _paging_switch_dir
global _paging_flush_tlb
global _paging_invalidate_page
global _paging_get_current_dir
global _paging_enable_nxe
global _paging_enable_global
global _paging_enable_wc

; Enable write combining by changing slot 4 of PAT msr from 6(write back) to 1 (write combining)
_paging_enable_wc:
    mov ecx, 0x277  ; IA32_PAT MSR
    rdmsr
    and edx, ~(0b111)
    or edx, 1
    wrmsr
    ret

_paging_enable_nxe:
    mov ecx, 0xC0000080      ; IA32_EFER MSR
    rdmsr                    ; eax=msr
    or eax, (1 << 11)
    wrmsr
    ret

_paging_enable_global:
    mov rax, cr4
    or rax, (1 << 7)
    mov cr4, rax
    ret

_paging_switch_dir:
    mov cr3, rdi
    ret

_paging_flush_tlb:
    mov rax, cr3
    mov cr3, rax
    ret

_paging_invalidate_page:
    invlpg [rdi]
    ret

_paging_get_current_dir:
    mov rax, cr3
    ret