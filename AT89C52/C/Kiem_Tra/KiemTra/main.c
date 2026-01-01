#include <REGX51.H>

unsigned int count = 0;

unsigned int tmp = 0;

unsigned int mode = 0;

unsigned int next_8 = 0;

unsigned int m, n = 0;

unsigned char sang_trai_phai[] = {
	0xFF, // 11111111
	0xFE, // 11111110
	0xFC, // 11111100
	0xF8, // 11111000
	0xF0, // 11110000
	0xE0, // 11100000
	0xC0, // 11000000
	0x80, // 10000000
	0x00	// 00000000
};

unsigned char tat_phai_trai[] = {
	0x00,	// 00000000
	0x80, // 10000000
	0xC0, // 11000000
	0xE0, // 11100000
	0xF0, // 11110000
	0xF8, // 11111000
	0xFC, // 11111100
	0xFE, // 11111110
	0xFF, // 11111111
};

unsigned char blink[] = {
	0xFF, // 11111111
	0x00,	// 00000000
	0xFF, // 11111111
	0x00,	// 00000000
	0xFF, // 11111111
	0x00,	// 00000000
	0xFF, // 11111111
	0x00	// 00000000
	
};

void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 123; j++);
}

void btn_setup(void)
{
	IT0 = 1;
	
	EX0 = 1;
	EA = 1;
	
	P3_2 = 1;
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

void btn_isr(void) interrupt 0
{
	mode += 1;
	if (mode == 4)
	{
		mode = 1;
	}
	
	tmp = 0;
}

void timer1_isr(void) interrupt 3
{
	TH1 = 0xD8;
	TL1 = 0xF0;
	
	count++;
	if (count >= 20)  // 20 x 10ms = 200ms
	{
		count = 0;
		
		if (mode == 0)
		{

		}
		
		else if (mode == 1)
		{
			P1 = sang_trai_phai[tmp];
		}
		
		else if (mode == 2)
		{
			P1 = tat_phai_trai[tmp];
		}
		
		else if (mode == 3)
		{
				P1 = blink[tmp];
		}
		
		tmp += 1;
		
		if (tmp == 9)
		{
			tmp = 0;
		}
	}
}

void main(void)
{
	
	btn_setup();
	
	timer_setup();
	
	while (1) 
	{

		if (mode == 0)
		{
			// Trai - Phai
			for (m = 0; m < 8; m++)
			{
				for (n = 0; n < 9; n++)
				{
					P1 = sang_trai_phai[next_8];
					next_8 += 1;
					if (next_8 == 9)
					{
						next_8 = 0;
					}
					delay_ms(200);
				}
			}
			
			// Phai - Trai
			for (m = 0; m < 8; m++)
			{
				for (n = 0; n < 9; n++)
				{
					P1 = tat_phai_trai[next_8];
					next_8 += 1;
					if (next_8 == 9)
					{
						next_8 = 0;
					}
					delay_ms(200);
				}
			}
			
			// Blink
			for (m = 0; m < 1; m++)
			{
				for (n = 0; n < 9; n++)
				{
					P1 = blink[next_8];
					next_8 += 1;
					if (next_8 == 9)
					{
						next_8 = 0;
					}
					delay_ms(200);
				}
			}
		}
	}
}
