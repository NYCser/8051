#include <REGX51.H>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SEGMENT_PORT P0
#define SELECT_PORT P2
#define SO_LED_7_HIEN_THI 8

#define LED_PORT P1

/* Private variables */
unsigned char digit_patterns[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x00
};

unsigned char gia_tri_hien_thi[SO_LED_7_HIEN_THI] = {
	10, 10, 10, 10,
	10, 10, 10 ,10
};

unsigned char vi_tri_hien_thi = 0;

unsigned int digit0, digit1, digit2, digit3, digit4, digit5, digit6, digit7;

unsigned int dem100_ms = 0;

unsigned int count_led_1 = 0;

unsigned int t_led_1 = 20;

unsigned int count_led_2 = 0;

unsigned int t_led_2 = 10;

volatile bit flag_led_1 = 0;

volatile bit flag_led_2 = 0;

// ==================== UART =======================

#define MAX_BUFFER 5

volatile unsigned char recvData;

volatile unsigned char buffer_index = 0;

volatile char string_buffer[MAX_BUFFER];

void UART_Init(void);

void UART_EnableInterrupt(void);

void UART_SendChar(char c);

void UART_SendString(char *str);

char UART_GetChar(void);

void UART_GetString(char *buffer, unsigned int max_length, char end_char);

volatile bit flag_rx;

void uart_handler(void);

// ==================================================

void setup_isr(void);

void hien_thi_7_doan(unsigned char vi_tri, unsigned char so);

void cap_nhat_hien_thi(void);

void led_1_handler(void);

void led_2_handler(void);

void main(void)
{
	LED_PORT = 0xFF;
	
	setup_isr();
	
	UART_Init();
	
	UART_EnableInterrupt();
	
	while (1)
	{
		if (flag_led_1)
		{
			flag_led_1 = 0;
			
			led_1_handler();
		}
		
		if (flag_led_2)
		{
			flag_led_2 = 0;
			
			led_2_handler();
		}
		
		if (flag_rx)
		{
			flag_rx = 0;
			
			uart_handler();
		}
	}
}

void led_1_handler(void)
{
	P1_0 = !P1_0;
}

void led_2_handler(void)
{
	P1_1 = !P1_1;
}

void uart_handler(void)
{
	
	unsigned int value;
	value = atoi(string_buffer);
	
	if (string_buffer[0] == '1')
	{
		UART_SendString("CONTROL LED 1\r\n");
		value = value % 10000;
		t_led_1 = value / 100;
	}
			
	else if (string_buffer[0] == '2')
	{
		UART_SendString("CONTROL LED 2\r\n");
		value = value % 10000;
		t_led_2 = value / 100;
	}
			
	else
	{
		UART_SendString("WRONG LED\r\n");
	}
}

void hien_thi_7_doan(unsigned char vi_tri, unsigned char so)
{
	
	SEGMENT_PORT = 0x00;
	SELECT_PORT = (SELECT_PORT & 0xE3) | (vi_tri << 2);
	SEGMENT_PORT = digit_patterns[so];
}

void setup_isr(void)
{
	// Init timer0_isr
	TMOD = 0x01;
	
	//2ms
	TH0 = 0xF8;
	TL0 = 0x30;
	ET0 = 1;
	
	// Init button0_isr
	EX0 = 1;
	IT0 = 1;
	P3_2 = 1;
	
	// Init button0_isr
	EX1 = 1;
	IT1 = 1;
	P3_3 = 1;
	
	// Cho phep tat ca
	EA = 1;
	
	// Start timer
	TR0 = 1;
}

// ======================= UART ==============================

void UART_ISR(void) interrupt 4
{
	if (RI)
	{
		RI = 0;
		recvData = SBUF;
        
		if (recvData == '\n' || recvData == '\r')
		{
			string_buffer[buffer_index] = '\0';
			flag_rx = 1;
			buffer_index = 0;
		}
		else if (buffer_index < MAX_BUFFER)
		{
			string_buffer[buffer_index++] = recvData;
		}
		else
		{
			memset(string_buffer, 0, MAX_BUFFER - 1);
			string_buffer[MAX_BUFFER] = '\0';
			UART_SendString("\r\nERROR\r\n");
		}
	}
}

void UART_Init(void)
{
	SCON = 0x50;
    
	TMOD &= 0x0F;
	TMOD |= 0x20;
    
	TH1 = 0xFD;
	TL1 = 0xFD;
	TR1 = 1;
    
	TI = 1;
    
	flag_rx = 0;
}

void UART_EnableInterrupt(void)
{
	ES = 1;
	EA = 1;
}

void UART_SendChar(char c)
{
	while (!TI);
	TI = 0;
	SBUF = c;
}

void UART_SendString(char *str)
{
	while (*str)
	{
		UART_SendChar(*str);
		str++;
	}
}

char UART_GetChar(void)
{
	while (!RI);
	RI = 0;
	return SBUF;
}

void UART_GetString(char *buffer, unsigned int max_length, char end_char)
{
	unsigned int i = 0;
	char c;
    
	do
	{
		c = UART_GetChar();
		if (c == end_char) 
		{
			buffer[i] = '\0';
			break;
		} 
		else 
		{
			buffer[i++] = c;
		}
	} while (i < max_length - 1);
    
	if (i == max_length - 1) 
	{
		buffer[i] = '\0';
	}
}

// ==========================================================

void cap_nhat_hien_thi(void)
{
	unsigned int tmp_t_led_1 = t_led_1 *100;
	unsigned int tmp_t_led_2 = t_led_2 *100;
	
	// LED 1
	
	digit0 = (tmp_t_led_1 / 1000) % 10; 
	digit1 = (tmp_t_led_1 / 100) % 10;
	digit2 = (tmp_t_led_1 / 10) % 10;
	digit3 = (tmp_t_led_1 / 1) % 10;
	
	gia_tri_hien_thi[7] = digit0;
	gia_tri_hien_thi[6] = digit1;
	gia_tri_hien_thi[5] = digit2;
	gia_tri_hien_thi[4] = digit3;
	
	// LED 2
	
	digit4 = (tmp_t_led_2 / 1000) % 10; 
	digit5 = (tmp_t_led_2 / 100) % 10;
	digit6 = (tmp_t_led_2 / 10) % 10;
	digit7 = (tmp_t_led_2 / 1) % 10;
	
	gia_tri_hien_thi[3] = digit4;
	gia_tri_hien_thi[2] = digit5;
	gia_tri_hien_thi[1] = digit6;
	gia_tri_hien_thi[0] = digit7;
}

void timer0_isr(void) interrupt 1
{
	// 2ms
	TH0 = 0xF8;
	TL0 = 0x30;
 
	cap_nhat_hien_thi();
	
	hien_thi_7_doan(vi_tri_hien_thi, gia_tri_hien_thi[vi_tri_hien_thi]);
    
	vi_tri_hien_thi++;
	
	if (vi_tri_hien_thi >= SO_LED_7_HIEN_THI)
	{
		vi_tri_hien_thi = 0;
	}
	
	dem100_ms++;
	if (dem100_ms > 25)	// 50ms
	{
		dem100_ms = 0;
		
		count_led_1++;
		count_led_2++;
		
		if (count_led_1 >= t_led_1 + 1)
		{
			count_led_1 = 0;
			
			flag_led_1 = 1;
		}
		
		if (count_led_2 >= t_led_2 + 1)
		{
			count_led_2 = 0;
			
			flag_led_2 = 1;
		}
		
	}
}

void button0_isr(void) interrupt 0
{
	t_led_1 += 5;
	t_led_2 += 5;
	
	if (t_led_1 >= 55)
	{
		t_led_1 = 20;
	}
	
	if (t_led_2 >= 55)
	{
		t_led_2 = 10;
	}
	
	count_led_1 = 0;
	count_led_2 = 0;
}

void button1_isr(void) interrupt 2
{
	t_led_1 -= 5;
	t_led_2 -= 5;
	
	if (t_led_1 <= 15)
	{
		t_led_1 = 50;
	}
	
	if (t_led_2 <= 5)
	{
		t_led_2 = 50;
	}
}