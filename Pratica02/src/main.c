#include "hw_types.h"
#include "soc_AM335x.h"

static void blinkintern(){
    HWREG(SOC_GPIO1_SETDATAOUT) |= (1 << 21);
    HWREG(SOC_GPIO1_SETDATAOUT) |= (1 << 23);
    for(volatile unsigned int i = 0; i < 1500000; i++);
    HWREG(SOC_GPIO1_CLEARDATAOUT) |= (1 << 21);
    HWREG(SOC_GPIO1_CLEARDATAOUT) |= (1 << 23);
    for(volatile unsigned int i = 0; i < 1500000; i++);
    HWREG(SOC_GPIO1_SETDATAOUT) |= (1 << 22);
    HWREG(SOC_GPIO1_SETDATAOUT) |= (1 << 24);
    for(volatile unsigned int i = 0; i < 1500000; i++);
    HWREG(SOC_GPIO1_CLEARDATAOUT) |= (1 << 22);
    HWREG(SOC_GPIO1_CLEARDATAOUT) |= (1 << 24);
    for(volatile unsigned int i = 0; i < 1500000; i++);
}

void _main(){

    HWREG(SOC_WDT_1_WPSR) = 0xAAAA; // primeira senha do wdt
    while ((HWREG(SOC_WDT_1_WWPS) & (1 << 4))); // verifica se foi realmente escrito algo, só continua quando for.
    HWREG(SOC_WDT_1_WPSR) = 0x5555; // segunda senha do wdt
    while ((HWREG(SOC_WDT_1_WWPS) & (1 << 4)));
    
    // gpio1_14 and gpio1_12
    HWREG(SOC_CM_PER_GPIO1) |= 0x2;
    HWREG(SOC_CONF_GPMC_A5) |= 0x7;
    HWREG(SOC_GPIO1_OE) &= ~(1 << 14);
    HWREG(SOC_GPIO1_OE) &= ~(1 << 12);
    // gpio2_1
    HWREG(SOC_CM_PER_GPIO2) |= 0x2;
    HWREG(SOC_CONF_GPMC_CLK) |= 0x7;
    HWREG(SOC_GPIO2_OE) &= ~(1 << 1);

    //LED INTERNOS
    // gpio1_21 gpio1_22 gpio1_23 and gpio1_24
    HWREG(SOC_GPIO1_OE) &= ~(1 << 21);
    HWREG(SOC_GPIO1_OE) &= ~(1 << 22);
    HWREG(SOC_GPIO1_OE) &= ~(1 << 23);
    HWREG(SOC_GPIO1_OE) &= ~(1 << 24);

    while(1){
        if((((HWREG(SOC_CM_PER_GPIO1) >> 16) & 0x3) != 0x3) && (((HWREG(SOC_CM_PER_GPIO2) >> 16) & 0x3) != 0x3)){
            // gpio2_1
            HWREG(SOC_GPIO2_SETDATAOUT) |= (1 << 1);
            for(volatile unsigned int i = 0; i < 23000000; i++);
            HWREG(SOC_GPIO2_CLEARDATAOUT) |= (1 << 1);
            // gpio1_14
            HWREG(SOC_GPIO1_SETDATAOUT) |= (1 << 14);
            for(volatile unsigned int i = 0; i < 5000000; i++);
            HWREG(SOC_GPIO1_CLEARDATAOUT) |= (1 << 14);
            // gpio1_12
            HWREG(SOC_GPIO1_SETDATAOUT) |= (1 << 12);
            for(volatile unsigned int i = 0; i < 23000000; i++);
            HWREG(SOC_GPIO1_CLEARDATAOUT) |= (1 << 12);

            blinkintern();
            blinkintern();
        }
    }
    
}