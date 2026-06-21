#ifndef TIMER_H
#define TIMER_H

void DMtimerinitClock(volatile unsigned int timernumber);

void DMtimerinitPostedmode(volatile unsigned int timernumber);

void delay_s(volatile unsigned int timernumber, volatile unsigned int s);

void delay_ms(volatile unsigned int timernumber, volatile unsigned int ms);

void DMtimerReset(volatile unsigned int timernumber);

void delayISR(volatile unsigned int timernumber, volatile unsigned int ms);

void dmtimerIsr(volatile unsigned int timernumber);


#endif