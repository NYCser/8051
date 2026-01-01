#include <REGX51.H>

// Mã s? t? 0-9 và mã ch? 'E' (index 10)
unsigned char seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x79};
unsigned char led_pattern[] = {0xFF, 0xFE, 0xFC, 0xF8, 0xF0, 0xE0, 0xC0, 0x80, 0x00, 0x00};

unsigned char count = 0;
bit is_error = 0;
bit flash = 0;
unsigned int flash_timer = 0;

// Chân k?t n?i nút b?m
sbit BTN = P3^2;

void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i=0; i<ms; i++) for(j=0; j<123; j++);
}

void select_led(unsigned char index) {
    unsigned char pos = (index > 0) ? (index - 1) : 0;
    P2 = (P2 & 0xF0) | (pos << 1) | 0x01;
}

// UART Functions (gi? nguyên các hàm b?n dã có)
void uart_init() {
    SCON = 0x50; TMOD &= 0x0F; TMOD |= 0x20;
    TH1 = 0xFD; TR1 = 1; TI = 1;
}



void uart_send_string(char *str) {
    while(*str) { while(!TI); TI = 0; SBUF = *str++; }
}

// Ngat Timer 0 quét LED
void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC; TL0 = 0x18;
    flash_timer++;
    if(flash_timer >= 500) { // M?i 500ms d?o tr?ng thái nh?p nháy
        flash = !flash;
        flash_timer = 0;
    }

    P0 = 0x00; 
    if (is_error) {
        if (flash) { select_led(8); P0 = seg_code[10]; } // Ch?p ch? E
    } else {
        select_led(count);
        P0 = seg_code[count];
    }
}



void main(void) {
    TMOD |= 0x01; ET0 = 1; EA = 1; TR0 = 1;
    uart_init();
    
    while(1) {
        // 1. KI?M TRA NÚT B?M (Polling)
        if (BTN == 0) { 
            delay_ms(20); // Ch?ng rung
            if (BTN == 0) {
                if (count < 9) {
                    count++;
                    P1 = led_pattern[count];
                } else {
                    is_error = 1;
                    uart_send_string("ERROR: OVERLOAD\r\n");
                }
                while(BTN == 0); // Ð?i nh? nút
            }
        }

        // 2. KI?M TRA UART
        if (RI) {
            char c = SBUF; RI = 0;
            if (c == 'S' || c == 's') {
                uart_send_string("Current Count: ");
                SBUF = count + '0'; // G?i con s? hi?n t?i
                while(!TI); TI = 0;
                uart_send_string("\r\n");
            } 
            else if (c == 'R' || c == 'r') {
                count = 0;
                is_error = 0;
                P1 = 0xFF;
                uart_send_string("System Reset\r\n");
            }
        }
    }
}