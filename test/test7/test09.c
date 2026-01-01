#include <REGX52.h>
#include<stdio.h>
unsigned char rev = 0;

unsigned char c;
void UART_init(void) {
	TMOD = 0x20;
	TH1 = 0xFD; //9600
	TL1 = 0xFD;
	TR1 = 1;
	SCON = 0x50; //8bit data, Timer1, enable Receive
	EA = 1;
	ES = 1;
}

void UART_sendchar (unsigned char c) {
	SBUF = c;
	while (TI == 0);
	TI = 0; 
}
char UART_getchar() {
	while (RI == 0);
	RI = 0;
	return SBUF;
}

void UART_sendingString(char *str) {
	while (*str) {
		UART_sendchar(*str);
		str++;
	}
}


void UART_sendInt(int num) {
	char buffer[7];
	sprintf(buffer, "%d", num);
	UART_sendingString(buffer);
}

void UART_sendFloat(float num) {
	char buffer[15];
	sprintf(buffer, "%f", num);
	UART_sendingString(buffer);
}

void UART_getString(char *buffer, unsigned int max_length) {
    unsigned int i = 0;
    char c;

    do {
        c = UART_getchar();     

        if (c == '\r') {        
            buffer[i] = '\0';   
            break;
        } else {
            buffer[i++] = c;    
        }

    } while (i < max_length - 1);

    if (i == max_length - 1) {
        buffer[i] = '\0';       
    }
}

void UART_getStringUntil(char *buffer, unsigned int max_length, char end_char) {
	unsigned int i = 0;
	char c;
	
	do {
		c = UART_getchar();
		if (c == end_char) {
			buffer[i] = '\0';
			break;
		} else {
			buffer[i++] = c;
		}
	} while (i < max_length - 1);
	
	if (i == max_length - 1) {
		buffer[i] = '\0';
	}
}

void isr_serial (void) interrupt 4 {
	if (RI == 1) {
		c  = SBUF;
		// X? lý rev ? dây
		UART_sendchar(c);
		RI = 0;
	}
	// X? lý khi g?i xong d? li?u
if (TI == 1) {
		// X? lý gì dó n?u mu?n khi g?i xong d? li?u
		TI = 0;
	}
}



void main(void) {
	char received_char;

	UART_init();
	// UART_sendingString("8051 UART Echo Demo\r\n");
	// UART_sendingString("Type 1 character and Enter:\r\n");
	
	while (1) {
		//received_char = UART_sendFloat(3.1456);
		//UART_sendingString("\rReceived Character: ");
		//UART_sendchar(received_char);
		//UART_sendchar('\r');
	}
}