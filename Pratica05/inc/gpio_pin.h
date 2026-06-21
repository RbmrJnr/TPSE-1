#ifndef GPIO_H
#define GPIO_H

void InitClockGPIO(volatile unsigned int n);

void setINOUT(volatile unsigned int n, volatile unsigned int NumGpio, volatile unsigned int key);

void gpioISR();

#endif