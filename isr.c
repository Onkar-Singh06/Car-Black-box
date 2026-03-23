/*
 *File:   isr.c
 *Author: onkar singh
 *Description:
 *Created on: 12 June, 2023, 5:17 PM
 */


#include <xc.h>
//#pragma config WDTE = OFF          //Watchdog Timmer Enable Bit (WDT disabled)
#include "main.h"
extern long int sec;
int return_time;
void __interrupt() isr(void)
{
    static unsigned int count = 0;
    
    if (TMR2IF == 1)
    {
        if (++count == 1250)
        {
            count = 0;
            
            if (sec > 0)
                sec--;
            else if (sec == 0 && return_time > 0)
                return_time--;
        }
        
        TMR2IF = 0;
    }
}