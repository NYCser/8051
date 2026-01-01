#include <REGX51.H>

sbit LED = P2^0;

unsigned int count = 0;

void timer1_isr(void) interrupt 3
{
    TH1 = 0xD8;
    TL1 = 0xF0;
    
    count++;
    if (count >= 300)  // 300 x 10ms = 3000ms = 3s
    {
        count = 0;
        LED = !LED;
    }
}

void timer_setup(void) 
{
    TMOD = 0x10;
    TH1 = 0xD8;
    TL1 = 0xF0;
    
    ET1 = 1;
    EA = 1;
    
    TR1 = 1;
}

void main (void)
{
    LED = 0;
    timer_setup();
    while (1)
    {
        
    }
    
}
