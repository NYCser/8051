#include <REGX51.H>

sbit LED = P2^0; 

volatile bit flag = 0; 
volatile unsigned char recvData; 

// Khoi tao UART mode 1, baudrate 9600 (Quartz 11.0592MHz)
void UART_Init(void) {
    SCON = 0x50;    // Mode 1: 8-bit UART, cho phep nhan (REN=1)
    TMOD &= 0x0F;   // Xoa bit Timer 1
    TMOD |= 0x20;   // Timer 1: Mode 2 (8-bit Auto Reload)
    TH1 = 0xFD;     // Baudrate 9600
    TR1 = 1;        // Bat Timer 1
    TI = 0;         // San sang gui
}

void UART_SendChar(char c) {
    SBUF = c;       // Ghi du lieu vao buffer
    while (TI == 0); // Doi cho den khi gui xong
    TI = 0;         // Xoa co TI
}

void UART_SendString(char *str) {
    while (*str) { 
        UART_SendChar(*str); 
        str++; 
    }
}

void UART_EnableInterrupt(void) {
    ES = 1; // Cho phep ngat UART
    EA = 1; // Cho phep ngat toan cuc
}

void UART_ISR(void) interrupt 4 {
    if (RI) { 
        RI = 0;         // Xoa co nhan
        recvData = SBUF; // Lay du lieu tu buffer
        flag = 1;       // Bat co bao da nhan du lieu
    }
}

void main(void) {
    LED = 1;        // Mac dinh tat LED (logic duong)
    UART_Init(); 
    UART_EnableInterrupt();
    
    while(1) {
        if(flag == 1) {
            if(recvData == '1') {
                LED = 0; // Sang LED
            } else {
                LED = 1; // Tat LED
            }
            UART_SendString("\rOK\r\n"); // Phan hoi lai Terminal
            flag = 0; // Xoa co flag sau khi xu ly xong
        }
    }
}