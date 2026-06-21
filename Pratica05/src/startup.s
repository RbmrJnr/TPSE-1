.equ INTC_BASE, 0x48200000

/* CPSR */
.equ CPSR_I,   0x80
.equ CPSR_F,   0x40
.equ CPSR_IRQ, 0x12
.equ CPSR_SVC, 0x13

/* Vector table */
_vector_table:
    ldr   pc, _reset
    ldr   pc, _undf
    ldr   pc, _swi
    ldr   pc, _pabt
    ldr   pc, _dabt
    nop
    ldr   pc, irq_addr   /* Correção do salto da interrupção */
    ldr   pc, _fiq

_reset: .word _start
_undf:  .word 0x4030CE24
_swi:   .word 0x4030CE28
_pabt:  .word 0x4030CE2C
_dabt:  .word 0x4030CE30
irq_addr: .word .irq_handler 
_fiq:   .word 0x4030CE3C


/* Startup Code */
_start:

    /* Set V=0 in CP15 SCTRL register */
    mrc    p15, 0, r0, c1, c0, 0    
    bic    r0, #(1 << 13)           
    mcr    p15, 0, r0, c1, c0, 0    

    /* Set vector address in CP15 VBAR register */
    ldr     r0, =_vector_table
    mcr     p15, 0, r0, c12, c0, 0  

    /* --- CORREÇÃO: CRIAÇÃO DA PILHA DE INTERRUPÇÃO (IRQ) --- */
    mrs r0, cpsr
    bic r0, r0, #0x1F            
    orr r0, r0, #CPSR_IRQ        
    msr cpsr_c, r0
    ldr sp, =0x8001B000          /* Define o Stack Pointer pro modo IRQ */

    /* --- CORREÇÃO: CRIAÇÃO DA PILHA PRINCIPAL E LIGA AS IRQS --- */
    mrs r0, cpsr
    bic r0, r0, #0x1F            
    orr r0, r0, #CPSR_SVC        
    orr r0, r0, #(CPSR_F)        
    and r0, r0, #~(CPSR_I)       
    msr cpsr_c, r0
    ldr sp, =0x80010000          /* Define o Stack Pointer pro C */

    bl _main

.loop:    b .loop 

/* IRQ ISR */
.irq_handler:
    stmfd sp!, {r0-r12, lr}
    MRS r11, spsr
    bl ISR_Handler 
    dsb
    msr spsr, r11
    ldmfd sp!, {r0-r12, lr}
    subs pc, lr, #4