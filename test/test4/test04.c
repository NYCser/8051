#include <REGX51.H>

// Mã s? 0,1,2,3 và ch? 'A' (index 4)
unsigned char seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x77};
// Các m?u sáng LED don cho t?ng Level
unsigned char led_lv[] = {0xFF, 0xFC, 0xF0, 0x00}; 

unsigned char mode = 0;
bit alarm_flag = 0;
unsigned int timer_blink = 0;
bit blink_bit = 0;

// --- C?u hình ch?n LED ---
void select_led(unsigned char pos_index) {
    // pos_index 0->Y0, 1->Y1...
    P2 = (P2 & 0xF0) | (pos_index << 1) | 0x01;
}

// --- UART Functions ---
void uart_init() {
    SCON = 0x50; TMOD &= 0x0F; TMOD |= 0x20; 
    TH1 = 0xFD; TR1 = 1; TI = 1;
}

void send_msg(char *s) {
    while(*s) { while(!TI); TI = 0; SBUF = *s++; }
}

// --- Ng?t Ngoài 0 (P3.2) ---
void external0_ISR(void) interrupt 0 {
    // Ch?ng rung don gi?n trong ng?t (th?c t? nên dùng timer)
    if (mode < 3) mode++;
    else mode = 0;
    
    // G?i thông báo ngay khi d?i mode
    send_msg("MODE CHANGED\r\n");
}

// --- Ng?t Timer 0 (Quét LED và t?o nh?p nháy) ---
void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC; TL0 = 0x18;
    timer_blink++;
    
    if(timer_blink >= 500) { 
        blink_bit = !blink_bit;
        timer_blink = 0;
    }

    P0 = 0x00; // Ch?ng lem
    if (alarm_flag) {
        if(blink_bit) { select_led(7); P0 = seg_code[4]; P1 = 0x00; }
        else { P1 = 0xFF; }
    } else {
        select_led(mode); // S? hi?n th? t?i v? trí tuong ?ng v?i Mode
        P0 = seg_code[mode];
        P1 = led_lv[mode];
    }
}

void init_all() {
    TMOD |= 0x01; ET0 = 1; 
    EX0 = 1; IT0 = 1; // Cho phép ng?t ngoài 0, ng?t theo c?nh xu?ng
    EA = 1; TR0 = 1;
    uart_init();
}

void main(void) {
    init_all();
    while(1) {
        if (RI) {
            char cmd = SBUF; RI = 0;
            if (cmd == 'Q' || cmd == 'q') {
                send_msg("STATUS: OK\r\n");
            }
            if (cmd == 'E') alarm_flag = 1; // Gi? l?p l?i t? xa
            if (cmd == 'R') alarm_flag = 0; // Reset l?i
        }
    }
}