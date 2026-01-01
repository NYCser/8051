#include <REGX51.H>
#include <stdio.h>
unsigned char seg_code[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
// LED buffer cho 1 LED 7 doan
unsigned char led_digit = 0;
// LED don ACTIVE LOW
unsigned char position ;
unsigned char led_pattern[9] = {
    0xFF, // 0 s?ng
    0xFE, // 1 s?ng
    0xFC, // 2 s?ng
    0xF8, // 3 s?ng
    0xF0, // 4 s?ng
    0xE0, // 5 s?ng
    0xC0, // 6 s?ng
    0x80, // 7 s?ng
    0x00  // 8 s?ng
};

/*unsigned char led_pattern[9] = {
    0xFE, // 1111 1110 (LED 0 sáng - c?c bên ph?i)
    0xFD, // 1111 1101 (LED 1 sáng)
    0xFB, // 1111 1011 (LED 2 sáng)
    0xF7, // 1111 0111 (LED 3 sáng)
    0xEF, // 1110 1111 (LED 4 sáng)
    0xDF, // 1101 1111 (LED 5 sáng)
    0xBF, // 1011 1111 (LED 6 sáng)
    0x7F, // 0111 1111 (LED 7 sáng - c?c bên trái)
    0xFF  // 1111 1111 (T?t c? t?t - tru?ng h?p s? 8 ho?c reset)

}; */

/*unsigned char led_pattern[9] = {
    0x7F, // Nh?p 0: Sáng LED P1.7 (1111 1111 -> 0111 1111)
    0xBF, // Nh?p 1: Sáng LED P1.6 (1011 1111)
    0xDF, // Nh?p 2: Sáng LED P1.5 (1101 1111)
    0xEF, // Nh?p 3: Sáng LED P1.4 (1110 1111)
    0xF7, // Nh?p 4: Sáng LED P1.3 (1111 0111)
    0xFB, // Nh?p 5: Sáng LED P1.2 (1111 1011)
    0xFD, // Nh?p 6: Sáng LED P1.1 (1111 1101)
    0xFE, // Nh?p 7: Sáng LED P1.0 (1111 1110)
    0xFF  // Nh?p 8: T?t h?t (ho?c tùy b?n ch?n)
};*/




// ham delay
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 123; j++); 
}


// an so va so hien thi tai 1 vi tri
//void select_led(void) {
    // D?ng LED cu?i: Y7 (111)
    //P2 = (P2 & 0xF8) | 0x07;
//}


// an so va so dich value = gia tri tu phai sang trai
void select_led(unsigned char index) {
		P2 = (P2 & 0xF0) | ((8-index) << 1) | 0x01; // dich tu trai sang phai dich tu phai
	// ( index - 1 ) dich tu phai sang trai
	
}


	
// UART FUNCTIONS
void uart_send_char(char c) {
    while(!TI);
    TI = 0;
	  SBUF = c;
} 

void uart_send_string(char *str) {
    while(*str) {
        uart_send_char(*str);
        str++;
    }
}

char uart_get_char(void) {
    while(!RI);
    RI = 0;
    return SBUF;
}
// Quet LED 7 do?n qua Timer0


//void timer0_ISR(void) interrupt 1 {
    //TH0 = 0xFC;
    //TL0 = 0x18;

    //select_led();         
    //P0 = seg_code[led_digit];
//}

void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC;
    TL0 = 0x18;
		P0 = 0x00;

    // Ch?n v? trí LED d?a trên s? dã nh?n
    select_led(led_digit);         
    // Xu?t mã s? dó ra Port 0
    P0 = seg_code[led_digit];
	
	 
}

void timer0_init(void) {
    TMOD |= 0x01;
    TH0 = 0xFC;
    TL0 = 0x18;
    ET0 = 1;
    EA  = 1;
    TR0 = 1;
}

void uart_init(void) {
			SCON = 0x50 ; 
			TMOD &= 0x0F ; 
			TMOD |= 0x20 ; 
			TH1 = 0xFD ; 
			TL1 = 0xFD ; 
			TR1 = 1 ; 
			TI = 1 ;
		}
// MAIN PROGRAM
void main(void) {
    char c;
    int num;

    timer0_init();
		uart_init() ; 

    uart_send_string("READY\r\n");

    while(1) {
        c = uart_get_char(); 
			
			
        // ch? nh?n s? 0?8
        if(c >= '0' && c <= '8') {
            num = c - '0';

            // cap nhat LED don
            P1 = led_pattern[num];

            // cap nhat LED 7 don
            led_digit = num;

            uart_send_string("RECEIVED:");
            uart_send_char(c);
            uart_send_string("\r\n");
        }
        else {
            uart_send_string("INVALID\r\n");
        }
    
	}		
}
		

/*
// ... (Các ph?n khai báo và hàm con gi? nguyên)

void main(void) {
    char c;
    int target_num; // S? m?c tiêu nh?n t? UART
    int i;          // Bi?n ch?y d? t?o hi?u ?ng sáng d?n

    timer0_init();
    uart_init(); 

    uart_send_string("READY\r\n");

    while(1) {
        c = uart_get_char(); 
        
        // Ch? nh?n s? t? 0 d?n 8
        if(c >= '0' && c <= '8') {
            target_num = c - '0';

            uart_send_string("RECEIVED:");
            uart_send_char(c);
            uart_send_string("\r\n");

            // --- ÐO?N MÃ T?O HI?U ?NG SÁNG D?N ---
            // Ch?y t? 0 d?n s? v?a nh?p
            for(i = 0; i <= target_num; i++) {
                led_digit = i;              // C?p nh?t s? hi?n th? trên LED 7 do?n
                P1 = led_pattern[i];        // C?p nh?t s? lu?ng LED don sáng d?n
                
                delay_ms(300);              // Ð?i 300ms gi?a m?i bu?c d? th?y hi?u ?ng
            }
            // --------------------------------------
        }
        else {
            uart_send_string("INVALID\r\n");
        }
    }       
}*/


		
