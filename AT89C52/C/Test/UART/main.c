#include <REGX51.H>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* --------- UART BEGIN -------- */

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

/* ---------- UART END --------- */

void main(void)
{
	UART_Init();
	
	UART_EnableInterrupt();
	
	UART_SendString("==== TRANG_THAI_BAN_DAU==== \r\n");
	
	while (1)
	{
		// ... uart_handler_tx();
		
		if (flag_rx)
		{
			flag_rx = 0;
			
			uart_handler_rx();
		}
	}
}

/* ========== UART FUNCTIONS ========== */

void uart_handler_tx(void)
{
	// ...
}

void uart_handler_rx(void)
{
	// unsigned int value;
	// value = atoi(string_buffer);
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
		}
		else if (buffer_index < MAX_BUFFER)
		{
			string_buffer[buffer_index++] = recvData;
		}
		else
		{
			// ... 
			UART_SendString("\r\nERROR!!!!!!!!!!!!!!!!!!! \r\n");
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