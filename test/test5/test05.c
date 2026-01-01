#include <REGX51.H>

// Khai báo mã LED
unsigned char seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
unsigned char led_pattern[] = {0xFF, 0xFE, 0xFC, 0xF8, 0xF0, 0xE0, 0xC0, 0x80, 0x00, 0x00};

// Bi?n di?u khi?n
unsigned char threshold = 0;
bit is_setting_mode = 0;
unsigned int flash_timer = 0;
bit blink_bit = 0;

// Ð?nh nghia nút nh?n th? 3 (Nút MODE)
sbit BTN_MODE = P3^4;

// --- Hàm ch?n v? trí LED ---
void select_led(unsigned char index) {
    unsigned char pos = (index > 0) ? (index - 1) : 0;
    P2 = (P2 & 0xF0) | (pos << 1) | 0x01;
}

// --- Kh?i t?o UART ---
void uart_init() {
    SCON = 0x50; TMOD &= 0x0F; TMOD |= 0x20; 
    TH1 = 0xFD; TR1 = 1; TI = 1;
}

void send_str(char *s) {
    while(*s) { while(!TI); TI = 0; SBUF = *s++; }
}

// --- Ng?t Ngoài 0 (Nút UP - P3.2) ---
void ext0_ISR(void) interrupt 0 {
    if (threshold < 9) {
        threshold++;
    } else {
        send_str("WARNING: MAX\r\n");
    }
}

// --- Ng?t Ngoài 1 (Nút DOWN - P3.3) ---
void ext1_ISR(void) interrupt 2 {
    if (threshold > 0) {
        threshold--;
    }
}

// --- Ng?t Timer 0 (Quét LED và Nháy c?nh báo) ---
void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC; TL0 = 0x18;
    flash_timer++;
    
    if(flash_timer >= 300) { // Nháy nhanh hon (300ms)
        blink_bit = !blink_bit;
        flash_timer = 0;
    }

    P0 = 0x00; // Ch?ng lem
    select_led(threshold);
    P0 = seg_code[threshold];

    // Ði?u khi?n LED don Port 1
    if (threshold == 9) {
        P1 = blink_bit ? 0x00 : 0xFF; // Nháy toàn b? khi d?t Max
    } else {
        P1 = led_pattern[threshold];
    }
}

void init_system() {
    TMOD |= 0x01; ET0 = 1; // Timer 0
    EX0 = 1; IT0 = 1;      // Ng?t ngoài 0 (C?nh xu?ng)
    EX1 = 1; IT1 = 1;      // Ng?t ngoài 1 (C?nh xu?ng)
    uart_init();
    EA = 1; TR0 = 1;
}

void main(void) {
    init_system();
    
    while(1) {
        // 1. Ki?m tra nút nh?n th? 3 (MODE) b?ng Polling
        if (BTN_MODE == 0) {
            unsigned int i;
            for(i=0; i<1000; i++); // Delay ch?ng rung don gi?n
            if (BTN_MODE == 0) {
                send_str("MODE BUTTON PRESSED\r\n");
                while(BTN_MODE == 0); // Ð?i nh? nút
            }
        }

        // 2. X? lý UART
        if (RI) {
            char cmd = SBUF; RI = 0;
            if (cmd == 'G' || cmd == 'g') {
                send_str("Current Threshold: ");
                SBUF = threshold + '0';
                while(!TI); TI = 0;
                send_str("\r\n");
            }
        }
    }
}