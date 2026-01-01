#include <REGX51.H>
#include <stdio.h>
#include <string.h>

#define MAX_LED_BUFFER 4

#define LED_PORT P2

volatile bit flag_rx;

volatile unsigned char recvData;

volatile unsigned char buffer_index = 0;

volatile char led_buffer[MAX_LED_BUFFER];

void UART_Init(void);

void UART_EnableInterrupt(void);

void UART_SendChar(char c);

void UART_SendString(char *str);

char UART_GetChar(void);

void UART_GetString(char *buffer, unsigned int max_length, char end_char);

void main(void)
{
	unsigned char i, value;
    
	UART_Init();
	UART_EnableInterrupt();
	UART_SendString("TERMINAL\r\n");
    
	while (1)
	{
		if (flag_rx)
		{
			flag_rx = 0;
			
			// Chuyen do chuoi thanh so
			value = 0;
			
			for (i = 0; led_buffer[i] != '\0' && i <= MAX_LED_BUFFER; i++)
			{
				if (led_buffer[i] == '0' || led_buffer[i] == '1')
				{
					value = (value << 1) | (led_buffer[i] - '0');
				}
				else
				{
					value = 0;
					UART_SendString("ERROR: Invalid input\r\n");
					break;
				}
			}
			
			if (led_buffer[i] == '\0')
			{
				LED_PORT = value | 0xF0;
				
				UART_SendString("==== MENU====\r\n");
				
				if (LED_PORT & 0x01)
				{
					UART_SendString("LED 0: sang\r\n");
				}
				else
				{
					UART_SendString("LED 0: tat\r\n");
				}
				
				if (LED_PORT & 0x02)
				{
					UART_SendString("LED 1: sang\r\n");
				}
				else
				{
					UART_SendString("LED 1: tat\r\n");
				}
				
				if (LED_PORT & 0x04)
				{
					UART_SendString("LED 2: sang\r\n");
				}
				else
				{
					UART_SendString("LED 2: tat\r\n");
				}
				
				if (LED_PORT & 0x08)
				{
					UART_SendString("LED 3: sang\r\n");
				}
				else
				{
					UART_SendString("LED 3: tat\r\n");
				}
			}
		}
	}
}

void UART_ISR(void) interrupt 4
{
	if (RI)
	{
		RI = 0;
		recvData = SBUF;
        
		// Luu tung ky tu v�o buffer
		if (recvData == '\n' || recvData == '\r')
		{
			led_buffer[buffer_index] = '\0';
			flag_rx = 1;
			buffer_index = 0;
		}
		else if (buffer_index < MAX_LED_BUFFER)
		{
			led_buffer[buffer_index++] = recvData;
		}
		else
		{
			//...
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