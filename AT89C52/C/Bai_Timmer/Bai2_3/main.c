#include <REGX51.H>

unsigned int count = 0;
int tmp = 0;

unsigned char led_pattern[] = {
	0xFF,
	0xFE,
	0xFC, 
	0xF8,
	0xF0,
	0xE0,
	0xC0,
	0x80,
	0x00
};

void timer_setup(void)
{
	TMOD = 0x10;
	
	TH1 = 0xD8;
	TL1 = 0xF0;
	
	ET1 = 1;
	EA = 1;
	
	TR1 = 1;
}

void timer1_isr(void) interrupt 3
{
	TH1 = 0xD8; 
	TL1 = 0xF0;
	
	count++;
	if (count >= 20)
	{
		count = 0;
		
		tmp++;
		
		if (tmp >= 9)
		{
			tmp = 0;
		}
		
		P2 = led_pattern[tmp];
	}
}

void main(void)
{
	P2 = 0xFF;
	timer_setup();
	
	while (1) 
	{

	}
}