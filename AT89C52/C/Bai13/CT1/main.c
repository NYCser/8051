#include <REGX51.H>
#include <string.h>

void UART_Init(void)
{
	SCON = 0x50;
	
	TMOD &= 0x0F;
	TMOD |= 0x20;
	TH1 = 0xFD;
	TL1 = 0xFD;
	
	TR1 = 1;
	
	TI = 1;
}

void UART_SendChar(char c)
{
	while (!TI);
	TI = 0;
	SBUF = c;
}

char UART_GetChar(void)
{
	while (!RI);
	RI = 0;
	return SBUF;
}

void UART_SendString(char *str)
{
	while (*str)
	{
		UART_SendChar(*str);
		str++;
	}
}

void main(void)
{
	char received_char;
	
	UART_Init();
	
	UART_SendString("8051 UART Echo Demo\r\n");
	UART_SendString("Type 1 charater and Enter:\r\n");
	
	while (1)
	{
		received_char = UART_GetChar();
		
		UART_SendString("\rReceived Character: ");
		
		UART_SendChar(received_char);
		UART_SendChar('\r');
	}
}