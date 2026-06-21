#include "hw_types.h"
#include "soc_AM335x.h"
#include "gpio_pin.h"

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

