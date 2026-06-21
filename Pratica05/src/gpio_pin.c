#include "hw_types.h"
#include "soc_AM335x.h"
#include "gpio_pin.h"
#include "uart.h"
#include <stdbool.h>

volatile bool flag_gpio;
volatile int key = 0;
volatile int key2 = 0;

void InitClockGPIO(volatile unsigned int n){
    switch(n){
    case 1:
        HWREG(SOC_CM_PER_GPIO1) |= 0x2;
        break;
    case 2:
        HWREG(SOC_CM_PER_GPIO2) |= 0x2;
        break;
    case 3:
        HWREG(SOC_CM_PER_GPIO3) |= 0x2;
        break;
    default:
        break;
    }
}

void setINOUT(volatile unsigned int n, volatile unsigned int NumGpio, volatile unsigned int key){
    switch (n){
    case 1:
        if(key == 0){
            HWREG(SOC_GPIO1_OE) &= ~(1 << NumGpio);
        }else{
            HWREG(SOC_GPIO1_OE) |= (1 << NumGpio);
        }
        break;
    case 2:
        if(key == 0){
            HWREG(SOC_GPIO2_OE) &= ~(1 << NumGpio);
        }else{
            HWREG(SOC_GPIO2_OE) |= (1 << NumGpio);
        }
        break;
    case 3:
        if(key == 0){
            HWREG(SOC_GPIO3_OE) &= ~(1 << NumGpio);
        }else{
            HWREG(SOC_GPIO3_OE) |= (1 << NumGpio);  
        }
        break;
    default:
        break;
    }
}

void gpioISR(void) {
    if (HWREG(SOC_GPIO1_IRQSTATUS_0) & (1 << 12)) {
        
        HWREG(SOC_GPIO1_IRQSTATUS_0) = (1 << 12);
        
        key = !key;
        
        flag_gpio = true; 
        printS("Botão 1 foi Pressionado\r\n", 26);
    }
    
    if(HWREG(SOC_GPIO2_IRQSTATUS_0) & (1 << 1)){
        
        HWREG(SOC_GPIO2_IRQSTATUS_0) = (1 << 1);
        
        key2 = !key2;
        
        flag_gpio = true;
        printS("Botão 2 foi Pressionado\r\n", 26);
    }
}

