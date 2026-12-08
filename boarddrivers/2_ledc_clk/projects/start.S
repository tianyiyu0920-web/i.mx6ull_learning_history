.equ __svc_stack_size, 0x200000
.equ __sys_stack_size, 0x200000
.equ __irq_stack_size, 0x1000
.equ __ddr_base, 0x80000000
.equ __svc_stack_top, __ddr_base + __svc_stack_size
.equ __sys_stack_top, __svc_stack_top + __sys_stack_size
.equ __irq_stack_top, __sys_stack_top + __irq_stack_size

.global _start
_start:
    ldr pc, =_reset_handler
    ldr pc, =_undefined_instruction_handler
    ldr pc, =_SVC_handler
    ldr pc, =_prefetch_abort_handler
    ldr pc, =_data_abort_handler
    ldr pc, =_notused_handler
    ldr pc, =_irq_handler
    ldr pc, =_fiq_handler

_reset_handler:
    /* Enable FPU / NEON (CP10 & CP11) */
    mrc p15, 0, r0, c1, c0, 2       @ 读 CPACR
    orr r0, r0, #(0xF << 20)        @ 允许特权与用户模式访问 CP10 和 CP11
    mcr p15, 0, r0, c1, c0, 2       @ 写回 CPACR
    isb
    mov r0, #0x40000000             @ 设置 FPEXC.EN = 1 (Bit 30)
    vmsr fpexc, r0

    cpsid i     @ disable IRQ
    /* disable I_Cache D_Cache MMU */
    mrc p15, 0, r0, c1, c0, 0
    bic r0, r0, #(1 << 12) @ I-Cache
    bic r0, r0, #(1 << 2)  @ D-Cache
    bic r0, r0, #(1 << 0)  @ MMU
    bic r0, r0, #(1 << 11) @ branch prediction
    bic r0, r0, #(1 << 1)  @ alignment check
    mcr p15, 0, r0, c1, c0, 0

    /* set vector base address */
    ldr r0, =0x87800000
    dsb
    isb
    mcr p15, 0, r0, c12, c0, 0
    dsb
    isb

    cpsie i     @ enable IRQ

    /* set irq stack */
    cps #0x12
    ldr sp, =__irq_stack_top

    /* set sys stack */
    cps #0x1f
    ldr sp, =__sys_stack_top

    /* set svc stack */
    cps #0x13
    ldr sp, =__svc_stack_top
 
.global __bss_start
_bss_start:
    .word __bss_start

.global __bss_end
_bss_end:
    .word __bss_end
/* clear BSS */
ldr r0, _bss_start
ldr r1, _bss_end
ldr r2, =0
bss_loop:
    cmp r0,r1
    bhs bss_end
    stmia r0!,{r2}
    b bss_loop

bss_end:

    b main

_undefined_instruction_handler:
    ldr r0, =_undefined_instruction_handler
    bx r0

_SVC_handler:
    ldr r0, =_SVC_handler
    bx r0   

_prefetch_abort_handler:
    ldr r0, =_prefetch_abort_handler    
    bx r0

_data_abort_handler:
    ldr r0, =_data_abort_handler
    bx r0

_notused_handler: 
    ldr r0, =_notused_handler
    bx r0   

_irq_handler:
    push {lr}
    push {r0-r3, r12}
    mrs r0, spsr
    push {r0}

    mrc p15, 4, r1, c15, c0, 0  @ get gic base
    add r1, r1, #0x2000
    ldr r0, [r1, #0xC]          @ read irq number

    push {r0, r1}

    cps #0x13

    push {lr}
    ldr r2, =system_irq_handler
    blx r2

    pop {lr}
    cps #0x12
    pop {r0, r1}
    str r0, [r1, #0x10]          @ write irq number to end of interrupt register

    pop {r0}
    msr spsr_cxsf, r0
    pop {r0-r3, r12}
    pop {lr}
    subs pc, lr, #4
    /* entire SVC mode */

_fiq_handler:
    ldr r0, =_fiq_handler
    bx r0
