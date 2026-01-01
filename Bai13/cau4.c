#include <REGX51.H>
#include <string.h> 
#include <stdio.h> 

// Dinh nghia cac chan LED
sbit LED1 = P1^0;
sbit LED2 = P1^1;
sbit LED3 = P1^2;
sbit LED4 = P1^3;

// Khai bao bien
char rx_char;

// Ham khoi tao UART: 9600 baud (Thach anh 11.0592MHz)
void uart_init() {
    SCON = 0x50; // Che do 1, cho phep nhan
    TMOD |= 0x20; // Timer 1 che do 2 (8-bit auto)
    TH1 = 0xFD;  // Baudrate 9600
    TR1 = 1;     // Chay Timer 1
    TI = 1;      // San sang gui
}

// Ham gui 1 ky tu qua UART
void send_char(char c) {
    while(!TI);
    TI = 0;
    SBUF = c;
}

// Ham gui chuoi ky tu
void send_str(char *s) {
    while(*s) {
        send_char(*s++);
    }
}

// Ham hien thi Menu va Trang thai
void display_menu() {
    // Xoa man hinh Terminal (ESC[2J) va dua con tro ve dau (ESC[H)


    send_str("DIEU KHIEN 4 LED DON \r\n");
    
    send_str("Phim 1: Bat/Tat LED 1 | Trang thai: "); send_str(LED1 ? "OFF" : "ON "); send_str("\r\n");
    send_str("Phim 2: Bat/Tat LED 2 | Trang thai: "); send_str(LED2 ? "OFF" : "ON "); send_str("\r\n");
    send_str("Phim 3: Bat/Tat LED 3 | Trang thai: "); send_str(LED3 ? "OFF" : "ON "); send_str("\r\n");
    send_str("Phim 4: Bat/Tat LED 4 | Trang thai: "); send_str(LED4 ? "OFF" : "ON "); send_str("\r\n");
	
    send_str("Phim A: Bat tat ca   | Phim S: Tat tat ca\r\n");
   
    send_str("Nhap lua chon cua ban: ");
}

void main() {
    // Khoi tao ban dau: Tat tat ca LED (LED noi Anode chung)
    P1 = 0xFF; 
    uart_init();
    
    // Hien thi menu lan dau
    display_menu();

    while(1) {
				
        if (RI) {
            rx_char = SBUF; // Doc ky tu nhan duoc
            RI = 0;         // Xoa co nhan
						display_menu();
            // Xu ly dieu khien dua tren ky tu nhap vao
            switch(rx_char) {
                case '1': LED1 = !LED1; break;
                case '2': LED2 = !LED2; break;
                case '3': LED3 = !LED3; break;
                case '4': LED4 = !LED4; break;
                case 'A': case 'a': 
                    LED1 = 0; LED2 = 0; LED3 = 0; LED4 = 0; 
                    break;
                case 'S': case 's': 
                    LED1 = 1; LED2 = 1; LED3 = 1; LED4 = 1; 
                    break;
                default: break;
            }
            
            // Moi lan dieu khien xong se ve lai menu moi
            //display_menu();
        }
    }
}