#include <REGX51.H>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SEGMENT_PORT P0
#define SELECT_PORT P2
#define SO_LED_7_HIEN_THI 8

sbit BTN_LIGHT = P3^5;

bit check_device = 0;

/* Private variables */
unsigned char digit_patterns[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x00
};

unsigned char gia_tri_hien_thi[SO_LED_7_HIEN_THI] = {
	10, 10, 10, 10,
	10, 10, 10 ,10
};

unsigned int digit0, digit1, digit2, digit3, digit4;

unsigned char vi_tri_hien_thi = 0;

unsigned int dem100_ms = 0;

bit light_state = 0;

bit fan_state = 0;

bit ac_state = 0;

unsigned int count_led = 0;

unsigned int t_led = 20;

volatile bit flag_led = 0;

void setup_isr(void);

void hien_thi_7_doan(unsigned char vi_tri, unsigned char so);

void btn_polling_init(void);

void btn_polling_handler(void);

void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 123; j++);
}

void led_handler(void);


// ==================== UART =======================

#define MAX_BUFFER 4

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

void uart_handler_rx(void);

void uart_handler_tx(void);

// ==================================================

void main(void)
{
	setup_isr();
	
	btn_polling_init();
	
	UART_Init();
	
	UART_EnableInterrupt();
	
		UART_SendString("==== TRANG_THAI_BAN_DAU==== \r\n");
	
	if (light_state == 0)
	{
		UART_SendString("LIGHT: OFF\r\n");
	}
	else
	{
		UART_SendString("LIGHT: ON\r\n");
	}
	
	if (fan_state == 0)
	{
		UART_SendString("FAN: OFF\r\n");
	}
	else
	{
		UART_SendString("FAN: ON\r\n");
	}
	
	if (ac_state == 0)
	{
		UART_SendString("AC: OFF\r\n");
	}
	else
	{
		UART_SendString("AC: ON\r\n");
	}
	
	UART_SendString("CAP_NHAT_T: ");
	
	while (1)
	{
		btn_polling_handler();
		
		if (check_device)
		{
			check_device = 0;
			uart_handler_tx();
		}
		
		if (flag_rx)
		{
			flag_rx = 0;
			
			uart_handler_rx();
		}
	}
}

// ======================= UART ==============================

void uart_handler_tx(void)
{
	UART_SendString("\r\n ==== CAP_NHAT_TRANG_THAI==== \r\n");
	
	if (light_state == 0)
	{
		UART_SendString("LIGHT: OFF\r\n");
	}
	else
	{
		UART_SendString("LIGHT: ON\r\n");
	}
	
	if (fan_state == 0)
	{
		UART_SendString("FAN: OFF\r\n");
	}
	else
	{
		UART_SendString("FAN: ON\r\n");
	}
	
	if (ac_state == 0)
	{
		UART_SendString("AC: OFF\r\n");
	}
	else
	{
		UART_SendString("AC: ON\r\n");
	}
	
	UART_SendString("CAP_NHAT_T: ");
	
}

void uart_handler_rx(void)
{
	unsigned int value;
	value = atoi(string_buffer);
	
	t_led = value / 100;
	
	UART_SendString("CAP_NHAT_T: ");
}

void led_handler(void)
{
	P1_0 = !P1_0;
}

void btn_polling_init(void)
{
	BTN_LIGHT = 1;
}

void btn_polling_handler(void)
{
	if (BTN_LIGHT == 0)
	{
		if (BTN_LIGHT == 0)
		{
			light_state = !light_state;
			check_device = 1;
			
			while (BTN_LIGHT == 0);
		}
	}
}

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
			count_led = 0;
		}
		else if (buffer_index < MAX_BUFFER)
		{
			string_buffer[buffer_index++] = recvData;
		}
		else
		{
			UART_SendString("\r\nERROR!!!!!!!!!!!!!!!!!!! \r\n");
			UART_SendString("NHAP_LAI: ");
			memset(string_buffer, 0, MAX_BUFFER - 1);
			string_buffer[MAX_BUFFER] = '\0';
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

void hien_thi_7_doan(unsigned char vi_tri, unsigned char so)
{
	
	SEGMENT_PORT = 0x00;
	SELECT_PORT = (SELECT_PORT & 0xE3) | (vi_tri << 2);
	SEGMENT_PORT = digit_patterns[so];
}

void setup_isr(void)
{
	// Init button0_isr
	EX0 = 1;
	IT0 = 1;
	P3_2 = 1;
	
	// Init button0_isr
	EX1 = 1;
	IT1 = 1;
	P3_3 = 1;
	
	// Init timer0_isr
	TMOD = 0x01;
	
	//2ms
	TH0 = 0xF8;
	TL0 = 0x30;
	ET0 = 1;
	
	// Cho phep tat ca
	EA = 1;
	
	// Start timer
	TR0 = 1;
}

void cap_nhat_hien_thi(void)
{
	unsigned int tmp_t_led = t_led *100;
	
	// LED 1
	
	digit0 = (tmp_t_led / 1000) % 10; 
	digit1 = (tmp_t_led / 100) % 10;
	digit2 = (tmp_t_led / 10) % 10;
	digit3 = (tmp_t_led / 1) % 10;
	
	gia_tri_hien_thi[3] = digit0;
	gia_tri_hien_thi[2] = digit1;
	gia_tri_hien_thi[1] = digit2;
	gia_tri_hien_thi[0] = digit3;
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
	if (dem100_ms > 20)	// 50ms
	{
		dem100_ms = 0;
		
		count_led++;
		
		if (count_led >= t_led + 1)
		{
			count_led = 0;
			
			flag_led = 1;
		}
		
	}
	
	if (flag_led)
	{
		flag_led = 0;
			
		led_handler();
	}
}

void button0_isr(void) interrupt 0
{
	check_device = 1;
	
	fan_state = !fan_state;
}

void button1_isr(void) interrupt 2
{
	check_device = 1;
	
	ac_state	= !ac_state;
}