#include "hw_types.h"
#include "soc_AM335x.h"
#include "wdt.h"

void activeWDT(){
    HWREG(SOC_WDT_1_WPSR) = 0xBBBB;
    while ((HWREG(SOC_WDT_1_WWPS) & (1 << 4)));
    HWREG(SOC_WDT_1_WPSR) = 0x5555;
    while ((HWREG(SOC_WDT_1_WWPS) & (1 << 4)));
}

void disableWDT(){
    HWREG(SOC_WDT_1_WPSR) = 0xAAAA;
    while ((HWREG(SOC_WDT_1_WWPS) & (1 << 4)));
    HWREG(SOC_WDT_1_WPSR) = 0x5555;
    while ((HWREG(SOC_WDT_1_WWPS) & (1 << 4)));
}