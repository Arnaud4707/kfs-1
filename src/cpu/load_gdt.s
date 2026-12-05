
.global setGdt
.type   setGdt, @function
.global reloadSegments
.type   reloadSegments, @function

.section .data

gdtr:
    .word 0
    .long 0

.section .text

setGdt:
    movw 4(%esp), %ax
    movw %ax, gdtr

    movl 8(%esp), %eax
    movl %eax, gdtr + 2

    lgdt gdtr
    ret

reloadSegments:
    /* Reload CS register containing code selector:*/
   ljmp   $0x08, $.reload_CS_kernel
   
.reload_CS_kernel:
   /* Reload data segment registers: */
   movw   $0x10, %ax
   movw   %ax, %ds
   movw   %ax, %es
   movw   %ax, %fs
   movw   %ax, %gs
   movw   %ax, %ss
   ret
