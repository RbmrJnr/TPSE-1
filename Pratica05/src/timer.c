#include "hw_types.h"
#include "soc_AM335x.h"
#include "timer.h"
#include <stdbool.h>

#define TIMER_OVERFLOW 0xFFFFFFFF
volatile bool flag_timer;

void DMtimerinitClock(volatile unsigned int timernumber){
    switch(timernumber){
        case 7:
            HWREG(0x44E00504) = 0x1;
            HWREG(SOC_CM_PER_TIMER7) |= 0x2;
            while ((HWREG(SOC_CM_PER_TIMER7) & 0x3) != 0x2);
            break;
        case 4:
            HWREG(SOC_CM_PER_TIMER4) |= 0x2;
            while ((HWREG(SOC_CM_PER_TIMER4) & 0x3) != 0x2);
            break;
        case 3:
            HWREG(SOC_CM_PER_TIMER3) |= 0x2;
            while ((HWREG(SOC_CM_PER_TIMER3) & 0x3) != 0x2);
            break;
        case 2:
            HWREG(SOC_CM_PER_TIMER2) |= 0x2;
            while ((HWREG(SOC_CM_PER_TIMER2) & 0x3) != 0x2);
            break;
        default:
            break;
        }
}

void DMtimerinitPostedmode(volatile unsigned int timernumber){
    switch (timernumber){
    case 7:
        HWREG(SOC_DMTIMER_7_REGS + SOC_DMTIMER_TSICR) |= 0x4;
        break;
    case 4:
        HWREG(SOC_DMTIMER_4_REGS + SOC_DMTIMER_TSICR) |= 0x4;
        break;
    case 3:
        HWREG(SOC_DMTIMER_3_REGS + SOC_DMTIMER_TSICR) |= 0x4;
        break;
    case 2:
        HWREG(SOC_DMTIMER_2_REGS + SOC_DMTIMER_TSICR) |= 0x4;
        break;
    default:
        break;
    }
}

void DMtimerReset(volatile unsigned int timernumber){
    switch (timernumber){
    case 7:
        while(HWREG(SOC_DMTIMER_7_REGS + SOC_DMTIMER_TWPS) & 0x1);
        HWREG(SOC_DMTIMER_7_REGS + SOC_DMTIMER_TCLR) &= ~(0x1);

        while((HWREG(SOC_DMTIMER_7_REGS + SOC_DMTIMER_TWPS) & 0x2));

        HWREG(SOC_DMTIMER_7_REGS + SOC_DMTIMER_TCRR) = 0x00000000;
        HWREG(SOC_DMTIMER_7_REGS + SOC_DMTIMER_TLDR) = 0x00000000;
        break;
    case 4: 
        while(HWREG(SOC_DMTIMER_4_REGS + SOC_DMTIMER_TWPS) & 0x1);
        HWREG(SOC_DMTIMER_4_REGS + SOC_DMTIMER_TCLR) &= ~(0x1);

        while((HWREG(SOC_DMTIMER_4_REGS + SOC_DMTIMER_TWPS) & 0x2));

        HWREG(SOC_DMTIMER_4_REGS + SOC_DMTIMER_TCRR) = 0x00000000;
        HWREG(SOC_DMTIMER_4_REGS + SOC_DMTIMER_TLDR) = 0x00000000;
        break;
    case 3:
        while(HWREG(SOC_DMTIMER_3_REGS + SOC_DMTIMER_TWPS) & 0x1);
        HWREG(SOC_DMTIMER_3_REGS + SOC_DMTIMER_TCLR) &= ~(0x1);

        while((HWREG(SOC_DMTIMER_3_REGS + SOC_DMTIMER_TWPS) & 0x2));

        HWREG(SOC_DMTIMER_3_REGS + SOC_DMTIMER_TCRR) = 0x00000000;
        HWREG(SOC_DMTIMER_3_REGS + SOC_DMTIMER_TLDR) = 0x00000000;
        break;
    case 2:
        while(HWREG(SOC_DMTIMER_2_REGS + SOC_DMTIMER_TWPS) & 0x1);
        HWREG(SOC_DMTIMER_2_REGS + SOC_DMTIMER_TCLR) &= ~(0x1);

        while((HWREG(SOC_DMTIMER_2_REGS + SOC_DMTIMER_TWPS) & 0x2));

        HWREG(SOC_DMTIMER_2_REGS + SOC_DMTIMER_TCRR) = 0x00000000;
        HWREG(SOC_DMTIMER_2_REGS + SOC_DMTIMER_TLDR) = 0x00000000;
        break;
    default:
        break;
    }
}

void delay_s(volatile unsigned int timernumber, volatile unsigned int s){

    volatile unsigned int baseaddr;
    switch(timernumber){
        case 2: baseaddr = SOC_DMTIMER_2_REGS; 
        break;
        case 3: baseaddr = SOC_DMTIMER_3_REGS; 
        break;
        case 4: baseaddr = SOC_DMTIMER_4_REGS; 
        break;
        case 7: baseaddr = SOC_DMTIMER_7_REGS; 
        break;
        default: break;
    }

    unsigned int ticks_needed = s * 24000000;

    while(HWREG(baseaddr + SOC_DMTIMER_TWPS) & 0x2); 
    HWREG(baseaddr + SOC_DMTIMER_TCRR) = 0x0;

    while(HWREG(baseaddr + SOC_DMTIMER_TWPS) & 0x1); 
    HWREG(baseaddr + SOC_DMTIMER_TCLR) |= 0x1;

    while(HWREG(baseaddr + SOC_DMTIMER_TCRR) < ticks_needed);

    while(HWREG(baseaddr + SOC_DMTIMER_TWPS) & 0x1); 
    HWREG(baseaddr + SOC_DMTIMER_TCLR) &= ~(0x1);
}

void delay_ms(volatile unsigned int timernumber, volatile unsigned int ms){

    volatile unsigned int baseaddr;
    switch(timernumber){
        case 2: baseaddr = SOC_DMTIMER_2_REGS; 
        break;
        case 3: baseaddr = SOC_DMTIMER_3_REGS; 
        break;
        case 4: baseaddr = SOC_DMTIMER_4_REGS; 
        break;
        case 7: baseaddr = SOC_DMTIMER_7_REGS; 
        break;
        default: break;
    }

    unsigned int ticks_needed = ms * 24000;

    while(HWREG(baseaddr + SOC_DMTIMER_TWPS) & 0x2); 
    HWREG(baseaddr + SOC_DMTIMER_TCRR) = 0x0;

    while(HWREG(baseaddr + SOC_DMTIMER_TWPS) & 0x1); 
    HWREG(baseaddr + SOC_DMTIMER_TCLR) |= 0x1;

    while(HWREG(baseaddr + SOC_DMTIMER_TCRR) < ticks_needed);

    while(HWREG(baseaddr + SOC_DMTIMER_TWPS) & 0x1); 
    HWREG(baseaddr + SOC_DMTIMER_TCLR) &= ~(0x1);
}

void delayISR(volatile unsigned int timernumber, volatile unsigned int ms){
    volatile unsigned int baseaddr;
    
    switch(timernumber){
        case 2: 
            baseaddr = SOC_DMTIMER_2_REGS; 
            break;
        case 3: 
            baseaddr = SOC_DMTIMER_3_REGS; 
            break;
        case 4: 
            baseaddr = SOC_DMTIMER_4_REGS; 
            break;
        case 7: 
            baseaddr = SOC_DMTIMER_7_REGS; 
            break;
        default: 
            return;

    }
    unsigned int countVal = TIMER_OVERFLOW - (ms * 24000);

    while(HWREG(baseaddr + SOC_DMTIMER_TWPS) & 0x2); 
    HWREG(baseaddr + SOC_DMTIMER_TCRR) = countVal;

    flag_timer = false;

    HWREG(baseaddr + SOC_DMTIMER_IRQENABLE_SET) = 0x2;

    while(HWREG(baseaddr + SOC_DMTIMER_TWPS) & 0x1); 
    HWREG(baseaddr + SOC_DMTIMER_TCLR) |= 0x1;

    while(flag_timer == false);

    while(HWREG(baseaddr + SOC_DMTIMER_TWPS) & 0x1); 
    HWREG(baseaddr + SOC_DMTIMER_TCLR) &= ~(0x1);

    HWREG(baseaddr + SOC_DMTIMER_IRQENABLE_CLR) = 0x2;
}

void dmtimerIsr(volatile unsigned int timernumber) {
    volatile unsigned int baseaddr;
    
    switch(timernumber){
        case 2: 
            baseaddr = SOC_DMTIMER_2_REGS; 
            break;
        case 3: 
            baseaddr = SOC_DMTIMER_3_REGS; 
            break;
        case 4: 
            baseaddr = SOC_DMTIMER_4_REGS; 
            break;
        case 7: 
            baseaddr = SOC_DMTIMER_7_REGS; 
            break;
        default: 
        return;
    }


    if (HWREG(baseaddr + SOC_DMTIMER_IRQSTATUS) & 0x2) {
        
        HWREG(baseaddr + SOC_DMTIMER_IRQSTATUS) = 0x2;
        
        flag_timer = true;
    }
}