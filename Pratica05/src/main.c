#include "hw_types.h"
#include "soc_AM335x.h"
#include "gpio_pin.h"
#include "wdt.h"
#include "timer.h"
#include "uart.h"
#include "interrupt.h"
#include <stdbool.h>

extern volatile bool flag_gpio;
extern volatile int key, key2;

void semafarorgb(){
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 14);
    delayISR(7, 3000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 14);

    if (key != 0 || key2 != 1) return;

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 15);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 14);
    delayISR(7, 1000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 15);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 14);

    if (key != 0 || key2 != 1) return;

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 15);
    delayISR(7, 3000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 15);
}

void rainbow() {
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 14);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return; 
    
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  14);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return;

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 13);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return;
    
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  13);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return;

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 15);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return;
    
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  15);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return;

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 14);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 13);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return;
    
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  14);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  13);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return;

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 14);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 15);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return;
    
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  14);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  15);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return;

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 13);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 15);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return;
    
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  13);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  15);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return;

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 14);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 13);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 15);
    delayISR(7, 500);
    if(key != 1 || key2 != 1) return;
    
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 14);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 13);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 15);
    delayISR(7, 500);
}

void queueled() {
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 21);
    delayISR(7, 500);
    if(key != 1 || key2 != 0) return;

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 21);
    delayISR(7, 500);
    if(key != 1 || key2 != 0) return;

    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 22);
    delayISR(7, 500);
    if(key != 1 || key2 != 0) return;

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 22);
    delayISR(7, 500);
    if(key != 1 || key2 != 0) return;

    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 23);
    delayISR(7, 500);
    if(key != 1 || key2 != 0) return;

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 23);
    delayISR(7, 500);
    if(key != 1 || key2 != 0) return;

    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 24);
    delayISR(7, 500);
    if(key != 1 || key2 != 0) return;

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 24);
    delayISR(7, 500);
}

void _main(){
    IntAINTCInit();
    disableWDT();
    InitClockGPIO(1);
    InitClockGPIO(2);

    HWREG(SOC_CONF_GPMC_AD12) = 0x37; // gpio1_12
    HWREG(SOC_CONF_GPMC_CLK) = 0x37; // gpio2_1
    HWREG(SOC_CONF_GPMC_AD13) = 0x7; // gpio1_13
    HWREG(SOC_CONF_GPMC_AD14) = 0x7; // gpio1_14
    HWREG(SOC_CONF_GPMC_AD15) = 0x7; // gpio1_15
    HWREG(SOC_CONF_GPMC_A5) = 0x7; // gpio1_21
    HWREG(SOC_CONF_GPMC_A6) = 0x7; // gpio1_22
    HWREG(SOC_CONF_GPMC_A7) = 0x7; // gpio1_23
    HWREG(SOC_CONF_GPMC_A8) = 0x7; // gpio1_24

    setINOUT(1, 21, 0); // setando gpio1_21 como output
    setINOUT(1, 22, 0); // setando gpio1_22 como output
    setINOUT(1, 23, 0); // setando gpio1_23 como output
    setINOUT(1, 24, 0); // setando gpio1_24 como output
    setINOUT(1, 13, 0); // setando gpio1_13 como output
    setINOUT(1, 14, 0); // setando gpio1_14 como output
    setINOUT(1, 15, 0); // setando gpio1_15 como output
    setINOUT(1, 12, 1); // SETANDO gpio1_12 como input
    setINOUT(2, 1, 1); // setando gpio2_1 como input

    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 13) | (1 << 14) | (1 << 15);
    
    DMtimerinitClock(7);
    DMtimerinitPostedmode(7);
    DMtimerReset(7);


    HWREG(SOC_AINTC_MIR3_CLEAR) = (1 << 2);
    HWREG(SOC_AINTC_MIR2_CLEAR) = (1 << 31);
    HWREG(SOC_AINTC_MIR1_CLEAR) = (1 << 0);

    HWREG(SOC_GPIO1_IRQSTATUS_SET_0) |= 1 << 12;
    HWREG(SOC_GPIO2_IRQSTATUS_SET_0) |= (1 << 1);

    HWREG(SOC_GPIO1_FALLINGDETECT) |= (1 << 12);
    HWREG(SOC_GPIO2_FALLINGDETECT) |= (1 << 1);

    


    while(1){
        if(flag_gpio == true){
            flag_gpio = false;
        }
        if(key == 0 && key2 == 0){
            HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 13) | (1 << 15) | (1 << 14);
            HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 21) | (1 << 22) | (1 << 23) | (1 << 24);
        }else if(key == 0 && key2 == 1){
            semafarorgb();
        }else if(key == 1 && key2 == 0){
            queueled();
        }else if(key == 1 && key2 == 1){
            rainbow();
            HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 21) | (1 << 22) | (1 << 23) | (1 << 24);
        }   
    }  
}