#include "hw_types.h"
#include "soc_AM335x.h"
#include "interrupt.h"
#include "gpio_pin.h"
#include "timer.h"
#include "uart.h"


void IntAINTCInit(void){
    HWREG(SOC_AINTC_SYSCONFIG) = (1 << 1);
    while ((HWREG(SOC_AINTC_SYSSTATUS) & 0x1) != 1);
    HWREG(SOC_AINTC_THRESHOLD) = 0xFF;
    printS("oi\r\n", 4);
}

void ISR_Handler(){
    unsigned intrNum;
    intrNum = HWREG(SOC_AINTC_INTC_SIR_IRQ) & 0x7F;
    switch (intrNum){
    case 98: // gpio1 A
        gpioISR();
        break;
    case 32:
        gpioISR();
        break;
    case 95:   
        dmtimerIsr(7);
        break;
    default:
        break;
    }
    HWREG(SOC_AINTC_CONTROL) = 0x1;
    
}

