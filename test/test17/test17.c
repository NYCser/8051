#include <REGX51.H>
unsigned char seg_code[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x79, 0x77};

unsigned char led_pattern[10] = {
    0xFF, // 0 LED sáng
    0xFE, // 1 LED sáng
    0xFC, // 2 LED sáng
    0xF8, // 3 LED sáng
    0xF0, // 4 LED sáng
    0xE0, // 5 LED sáng
    0xC0, // 6 LED sáng
    0x80, // 7 LED sáng
    0x00, // 8 LED sáng
    0x00  // 9 LED sáng (h?t Port 1)
};
unsigned char led_lv[] = {0xFF, 0xFC, 0xF0, 0x00}; 
unsigned char led_digit = 0;   // Giá tr? con s? hi?n th?
unsigned int ms_tick = 0;      // Bi?n d?m mili giây
bit is_running = 0;            // Tr?ng thái h? th?ng (1: dang d?m, 0: ch?)
bit blink_state = 1;           // Tr?ng thái nh?p nháy khi k?t thúc



unsigned char count = 0;
bit is_error = 0;
bit flash = 0;
unsigned int flash_timer = 0;



// 1. T?t/B?t toàn b? LED (Active Low)
void Led_All_Off() { P1 = 0xFF; }
void Led_All_On()  { P1 = 0x00; }

// 2. Nh?p nháy toàn b? LED (G?i trong loop ho?c Timer)
void Led_Blink_All() {
    P1 = blink_flag ? 0x00 : 0xFF;
}

// 3. Sáng LED theo m?c d? (Level 0-8)
// Ví d?: Level 3 -> 3 LED cu?i sáng
void Led_Set_Level(unsigned char lv) {
    if (lv == 0) P1 = 0xFF;
    else P1 = ~(0xFF >> (8 - lv));
}

// 4. Sáng du?i (Chase) - Di chuy?n 1 di?m sáng
void Led_Chase_Step(unsigned char step) {
    P1 = ~(1 << (step % 8));
}

// 5. Sáng tích luy (Filling) - Sáng d?n t? ph?i sang trái
void Led_Fill_Step(unsigned char step) {
    P1 = ~(0xFF >> (7 - (step % 8)));
}

// 6. Ði?u khi?n bit don l? (Sáng ho?c T?t 1 LED c? th?)
void Led_Write_Pin(unsigned char pin, bit state) {
    if (state == 1) P1 &= ~(1 << pin); // Sáng (0)
    else P1 |= (1 << pin);            // T?t (1)
}






void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i=0; i<ms; i++) for(j=0; j<123; j++);
}

void select_led(unsigned char index) {
    unsigned char pos = (index > 0) ? (index - 1) : 0;
    P2 = (P2 & 0xF0) | (pos << 1) | 0x01;
}


void uart_init() {
    SCON = 0x50; TMOD &= 0x0F; TMOD |= 0x20;
    TH1 = 0xFD; TR1 = 1; TI = 1;
}

void uart_send_string(char *str) {
    while(*str) { while(!TI); TI = 0; SBUF = *str++; }
}

char uart_get_char(void) {
    while(!RI); RI = 0;
    return SBUF;
}

void timer0_init(void) {
    TMOD |= 0x01;
    TH0 = 0xFC; TL0 = 0x18;
    ET0 = 1; EA = 1; TR0 = 1;
}

// ham nhap nhay led khi ket thuc
void alarm_blink() {
    unsigned char i;
    for(i = 0; i < 6; i++) { 
        blink_state = !blink_state;
        {
            unsigned int d;
            for(d = 0; d < 30000; d++); 
        }
    }
    blink_state = 1; 
}

// --- Ng?t Ngoài 0 (P3.2) ---
void external0_ISR(void) interrupt 0 {
    // Ch?ng rung don gi?n trong ng?t (th?c t? nên dùng timer)
    if (mode < 3) mode++;
    else mode = 0;
    
    // G?i thông báo ngay khi d?i mode
    send_msg("MODE CHANGED\r\n");
}


void ext1_ISR(void) interrupt 2 {
    // Code x? lý nhanh khi b?m nút 2
}


