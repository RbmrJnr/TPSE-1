#include "hw_types.h"
#include "soc_AM335x.h"
#include "uart.h"

void putCh ( unsigned char c ){
    while(!(HWREG(SOC_UART_0_LRS) & (1<<5)));
    HWREG(SOC_UART_0_THR) = c;
}/* ----- end of function putCh ----- */

unsigned int printS ( unsigned char *str, unsigned int length ){
    for(int i = 0; i < length; i++)
        putCh(str[i]);
    return(length);
}/* ----- end of function printS ----- */

char scanfS(void){
    if(HWREG(SOC_UART_0_LRS) & (1<<0)) {
        return HWREG(SOC_UART_0_RHR); 
    }
    return '\0';
}