#include <REGX51.H>

sbit NUTA = P3^0;
sbit NUTB = P3^1;

#define SEGMENT_PORT P0
#define SELECT_PORT P2

unsigned int count = 0;
unsigned int tmp = 1;
unsigned int delay_time = 100;
bit is_paused = 0;

// LED 7 do?n
unsigned char digit_patterns[] = {
	0x3F, // 0
	0x06, // 1
	0x5B, // 2
	0x4F, // 3
	0x66, // 4
	0x6D, // 5
	0x7D, // 6
	0x07, // 7
	0x7F, // 8
	0x6F  // 9
};

unsigned char led_pattern[] = {
	0x3C, // 0b00111100
	0xBC, // 0b10111100
	0xFC, // 0b11111100
	0xFE, // 0b11111110
	0xFF  // 0b11111111
};

void delay_ms(unsigned int ms)
{
	unsigned int i, j;
	for (i = 0; i < ms; i++)
		for (j = 0; j < 123; j++);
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

void external_button_setup(void)
{
	IT0 = 1;
	IT1 = 1;
	EX0 = 1;
	EX1 = 1;
	EA = 1;
}

void external1_isr_nutC(void) interrupt 0
{
	is_paused = 1;
	P2 = (P2 & 0x3C) | (led_pattern[4] & 0xC3);  // Sáng h?t
}

void external2_isr_nutD(void) interrupt 2
{
	is_paused = 0;
	tmp = 0;
	count = 0;
}

void timer1_isr(void) interrupt 3
{
	TH1 = 0xD8;
	TL1 = 0xF0;
	
	if (!is_paused)
	{
		count++;
		if (count >= delay_time)
		{
			count = 0;
			P2 = (P2 & 0x3C) | (led_pattern[tmp] & 0xC3);
			tmp++;
			if (tmp >= 5)
			{
				tmp = 0;
			}
		}
	}
}

void button_setup_polling(void)
{
	P3_0 = 1;
	P3_1 = 1;
}

// Ð?m s? LED ÐANG SÁNG ? P2.7, P2.6, P2.1, P2.0 (Cathode chung)
unsigned char count_leds(void)
{
	unsigned char pattern = P2 & 0xC3;  // L?y bit 7,6,1,0
	unsigned char led_count = 0;
	
	// Cathode chung: bit = 0 ? LED SÁNG
	// Ð?m t? TRÁI sang PH?I
	if (!(pattern & 0x80)) led_count++;  // P2.7 (LED trái nh?t)
	if (!(pattern & 0x40)) led_count++;  // P2.6
	if (!(pattern & 0x02)) led_count++;  // P2.1
	if (!(pattern & 0x01)) led_count++;  // P2.0 (LED ph?i nh?t)
	
	return led_count;
}

// Hi?n th? LED 7 do?n (5 LED)
void display_7seg(void)
{
	unsigned char num_leds;
	unsigned int speed_display;
	unsigned char digit0, digit1, digit2, digit3, digit4;
	
	// S? LED dang sáng
	num_leds = count_leds();
	
	// T?c d? (ms)
	speed_display = delay_time * 10;
	
	// Tách ch? s?
	digit0 = num_leds;                      // S? LED sáng
	digit1 = (speed_display / 1000) % 10;   // Nghìn
	digit2 = (speed_display / 100) % 10;    // Tram
	digit3 = (speed_display / 10) % 10;     // Ch?c
	digit4 = (speed_display / 1) % 10;      // Ðon v?
	
	// Quét 5 LED 7 do?n
	// LED 0: S? LED sáng (trái nh?t)
	SELECT_PORT = (SELECT_PORT & 0xC3) | (0x07 << 2);
	SEGMENT_PORT = digit_patterns[digit0];
	delay_ms(2);
	
	// LED 1: Nghìn ms
	SELECT_PORT = (SELECT_PORT & 0xC3) | (0x03 << 2);
	SEGMENT_PORT = digit_patterns[digit1];
	delay_ms(2);
	
	// LED 2: Tram ms
	SELECT_PORT = (SELECT_PORT & 0xC3) | (0x02 << 2);
	SEGMENT_PORT = digit_patterns[digit2];
	delay_ms(2);
	
	// LED 3: Ch?c ms
	SELECT_PORT = (SELECT_PORT & 0xC3) | (0x01 << 2);
	SEGMENT_PORT = digit_patterns[digit3];
	delay_ms(2);
	
	// LED 4: Ðon v? ms (ph?i nh?t)
	SELECT_PORT = (SELECT_PORT & 0xC3) | (0x00 << 2);
	SEGMENT_PORT = digit_patterns[digit4];
	delay_ms(2);
}

void button_task(void)
{
	if (NUTA == 0)
	{
		delay_ms(20);
		if (NUTA == 0)
		{
			delay_time += 50;
			
			if (delay_time >= 300)
			{
				delay_time = 300;
			}
			while (NUTA == 0);
		}
	}
	
	if (NUTB == 0)
	{
		delay_ms(20);
		if (NUTB == 0)
		{
			if (delay_time > 50)
			{
				delay_time -= 50;
			}
			
			if (delay_time <= 50)
			{
				delay_time = 50;
			}
			while (NUTB == 0);
		}
	}
}

void main(void)
{
	P2 = (P2 & 0x3C) | (led_pattern[0] & 0xC3);
	SEGMENT_PORT = 0x00;
	
	external_button_setup();
	button_setup_polling();
	timer_setup();
	
	P2_4 = 0;
	
	while (1)
	{
		button_task();
		display_7seg();
	}
}