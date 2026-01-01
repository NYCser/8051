#include <REGX51.H>

// Khai báo mã LED 7 do?n (0-9)
unsigned char seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
// M?u LED don sáng theo giá tr? (Active Low)
unsigned char led_pattern[] = {0xFF, 0xFE, 0xFC, 0xF8, 0xF0, 0xE0, 0xC0, 0x80, 0x00, 0x00};

// Bi?n di?u khi?n
unsigned char threshold = 0;
bit is_setting_mode = 0; // 0: Ho?t d?ng, 1: Cài d?t
unsigned int flash_timer = 0;
bit blink_bit = 0;

// Ð?nh nghia nút nh?n MODE (P3.4) - Polling
sbit BTN_MODE = P3^4;

// --- Hàm ch?n v? trí LED (IC 74138) ---
void select_led(unsigned char index) {
    unsigned char pos = (index > 0) ? (index - 1) : 0;
    P2 = (P2 & 0xF0) | (pos << 1) | 0x01; // Gi? P2.0 (E3) m?c cao
}

// --- Giao ti?p UART ---
void uart_init() {
    SCON = 0x50; TMOD &= 0x0F; TMOD |= 0x20; 
    TH1 = 0xFD; TR1 = 1; TI = 1;
}

void send_str(char *s) {
    while(*s) { while(!TI); TI = 0; SBUF = *s++; }
}

// Hàm g?i giá tr? hi?n t?i qua UART
void send_threshold_status() {
    send_str("Current Threshold: ");
    while(!TI); TI = 0;
    SBUF = threshold + '0'; // Chuy?n s? sang ký t? ASCII
    while(!TI); TI = 0;
    send_str("\r\n");
}

// --- Ng?t Ngoài 0 (Nút UP - P3.2) ---
void ext0_ISR(void) interrupt 0 {
    if (threshold < 9) {
        threshold++;
        send_threshold_status(); // G?i UART ngay khi nh?n
    } else {
        send_str("WARNING: MAXIMUM REACHED\r\n");
    }
}

// --- Ng?t Ngoài 1 (Nút DOWN - P3.3) ---
void ext1_ISR(void) interrupt 2 {
    if (threshold > 0) {
        threshold--;
        send_threshold_status(); // G?i UART ngay khi nh?n
    }
}

// --- Ng?t Timer 0 (Quét LED và Nháy c?nh báo) ---
void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC; TL0 = 0x18;
    flash_timer++;
    
    if(flash_timer >= 300) { 
        blink_bit = !blink_bit;
        flash_timer = 0;
    }

    P0 = 0x00; // Ch?ng lem
    select_led(threshold);
    P0 = seg_code[threshold];

    // Ch? d? hi?n th? LED don Port 1
    if (threshold == 9) {
        P1 = blink_bit ? 0x00 : 0xFF; // Nh?p nháy toàn b? khi d?t Max
    } else {
        if (is_setting_mode) {
            // Hi?u ?ng sáng du?i don gi?n cho ch? d? cài d?t
            P1 = ~(1 << (flash_timer / 40)); 
        } else {
            P1 = led_pattern[threshold]; // Sáng theo giá tr?
        }
    }
}

void main(void) {
    // Kh?i t?o h? th?ng
    TMOD |= 0x01; ET0 = 1; 
    EX0 = 1; IT0 = 1; // Ng?t ngoài 0 (UP)
    EX1 = 1; IT1 = 1; // Ng?t ngoài 1 (DOWN)
    uart_init();
    EA = 1; TR0 = 1;

    send_str("SYSTEM READY\r\n");

    while(1) {
        // Ki?m tra nút MODE (P3.4)
        if (BTN_MODE == 0) {
            unsigned int i;
            for(i = 0; i < 1000; i++); // Ch?ng rung
            if (BTN_MODE == 0) {
                is_setting_mode = !is_setting_mode; // Ð?o ch? d?
                if (is_setting_mode) send_str("MODE: SETTING\r\n");
                else send_str("MODE: NORMAL\r\n");
                while(BTN_MODE == 0); // Ð?i nh? nút
            }
        }
    }
}