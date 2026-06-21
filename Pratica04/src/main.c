#include "hw_types.h"
#include "../inc/soc_AM335x.h"
#include "gpio_pin.h"
#include "wdt.h"
#include "timer.h"
#include "uart.h"

void _main(){
    disableWDT();

    InitClockGPIO(1);
    HWREG(SOC_CONF_GPMC_A5) |= 0x7;  // gpio1_21
    HWREG(SOC_CONF_GPMC_AD12) |= 0x7; // gpio1_12
    setINOUT(1, 21, 0); // setando gpio1_21 como output
    setINOUT(1, 12, 0); // setando gpio1_12 como output
    
    DMtimerinitClock(7);
    DMtimerinitPostedmode(7);
    DMtimerReset(7);


    volatile char *menu = "--------- Menu ---------\r\nDigite 1: A Cada 1 segundo o buzzer apita\r\nDigite 2: A Cada 10 segundos o buzzer apita\r\nDigite 3: A Cada 1 minuto o buzzer apita\r\n";
    volatile char *aviso = "Aviso: a cada 10 apitos, o sistema volta a aguardar um comando\r\n";
    printS((unsigned char*)menu, 160);
    printS((unsigned char*)aviso, 64);

    char opcao;
    int temp = 0;

    while (1){
        int opflag = 0; 

        while(opflag == 0){
            opcao = scanfS();
            switch (opcao) {
                case '1':
                    temp = 950;       // 1 segundo 
                    opflag = 1;       
                    break;
                case '2':
                    temp = 9950;      // 10 segundos 
                    opflag = 1;      
                    break;
                case '3':
                    temp = 59950;     // 1 minuto
                    opflag = 1;          
                    break;
                default:
                    break;
            }
        }

        for (int i = 0; i < 10; i++) {
            HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 21);
            HWREG(SOC_GPIO1_SETDATAOUT) = (1 << 12);
            
            delay_ms(7, 50);
            
            HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 21);
            HWREG(SOC_GPIO1_CLEARDATAOUT) = (1 << 12);
            
            delay_ms(7, temp);
        }
    }
}