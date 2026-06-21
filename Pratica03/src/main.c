#include "hw_types.h"
#include "soc_AM335x.h"
#include "gpio_pin.h"

void delay(volatile unsigned int a){
    for(volatile unsigned int i = 0; i < a; i++);
}

void semafarorgb(){
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 14);
    for(volatile unsigned int i = 0; i < 23000000; i++);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 14);

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 15);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 14);
    for(volatile unsigned int i = 0; i < 5000000; i++);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 15);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 14);

    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 15);
    for(volatile unsigned int i = 0; i < 23000000; i++);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 15);
}

void rainbow(){
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 14);
    delay(1000000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  14);
    delay(1000000);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 13);
    delay(1000000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  13);
    delay(1000000);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 15);
    delay(1000000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  15);
    delay(1000000);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 14);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 13);
    delay(1000000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  14);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  13);
    delay(1000000);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 14);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 15);
    delay(1000000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  14);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  15);
    delay(1000000);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 13);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 15);
    delay(1000000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  13);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 <<  15);
    delay(1000000);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 14);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 13);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 15);
    delay(1000000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 14);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 13);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 15);
    delay(1000000);
}

void queueled(){
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 21);
    delay(1000000);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 21);
    delay(1000000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 22);
    delay(1000000);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 22);
    delay(1000000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 23);
    delay(1000000);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 23);
    delay(1000000);
    HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 24);
    delay(1000000);
    HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 24);
    delay(1000000);
}



void _main(){
    InitClockGPIO(1);
    InitClockGPIO(2);
    HWREG(SOC_CONF_GPMC_AD12) |= 0x17; // gpio1_12
    HWREG(SOC_CONF_GPMC_CLK) |= 0x17; // gpio2_1
    HWREG(SOC_CONF_GPMC_AD13) |= 0x7; // gpio1_13
    HWREG(SOC_CONF_GPMC_AD14) |= 0x7; // gpio1_14
    HWREG(SOC_CONF_GPMC_AD15) |= 0x7; // gpio1_15
    HWREG(SOC_CONF_GPMC_A5) |= 0x7; // gpio1_21
    HWREG(SOC_CONF_GPMC_A6) |= 0x7; // gpio1_22
    HWREG(SOC_CONF_GPMC_A7) |= 0x7; // gpio1_23
    HWREG(SOC_CONF_GPMC_A8) |= 0x7; // gpio1_24
    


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
    

    HWREG(SOC_WDT_1_WPSR) = 0xAAAA;
    while ((HWREG(SOC_WDT_1_WWPS) & (1 << 4)));
    HWREG(SOC_WDT_1_WPSR) = 0x5555;
    while ((HWREG(SOC_WDT_1_WWPS) & (1 << 4)));
    volatile unsigned int key = 0;
    volatile unsigned int key2 = 0;
    while(1){
        if(((HWREG(SOC_GPIO2_DATAIN) >> 1) & 0x1) == 0){
            key = !key;

            while(((HWREG(SOC_GPIO2_DATAIN) >> 1) & 0x1) == 0);
        }
        if(((HWREG(SOC_GPIO1_DATAIN) >> 12) & 0x1) == 0){
            key2 = !key2;
            
            while(((HWREG(SOC_GPIO1_DATAIN) >> 12) & 0x1) == 0);
        }
        
        if((((HWREG(SOC_CM_PER_GPIO1) >> 16) & 0x3) != 0x3)){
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
}