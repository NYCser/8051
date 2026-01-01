#include <REGX51.H>
unsigned char seg_code[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};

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

unsigned char led_digit = 0;   // Giá tr? con s? hi?n th?
unsigned int ms_tick = 0;      // Bi?n d?m mili giây
bit is_running = 0;            // Tr?ng thái h? th?ng (1: dang d?m, 0: ch?)
bit blink_state = 1;           // Tr?ng thái nh?p nháy khi k?t thúc

// --- HÀM CH?N V? TRÍ LED (74HC138) ---
void select_led(unsigned char index) {
    unsigned char pos;
    pos = (index > 0) ? (index - 1) : 0; 
    P2 = (P2 & 0xF0) | (pos << 1) | 0x01; // P2.0 là E3 (Enable)
}

// --- UART FUNCTIONS ---
void uart_init(void) {
    SCON = 0x50; 
    TMOD &= 0x0F; TMOD |= 0x20; 
    TH1 = 0xFD; TL1 = 0xFD; // 9600 baud
    TR1 = 1; TI = 1;
}

void uart_send_string(char *str) {
    while(*str) {
        while(!TI); TI = 0;
        SBUF = *str++;
    }
}

char uart_get_char(void) {
    while(!RI); RI = 0;
    return SBUF;
}

// --- TIMER 0 ISR (QUÉT LED MoI 1MS) ---
void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC; TL0 = 0x18; // N?p l?i giá tr? 1ms
    
    // Tang bi?n d?m th?i gian n?u dang trong ch? d? ch?y
    if (is_running) ms_tick++;

    // Quét LED 7 do?n
    P0 = 0x00; // Ch?ng lem
    if (blink_state) {
        select_led(led_digit);
        P0 = seg_code[led_digit];
    }
}

void timer0_init(void) {
    TMOD |= 0x01;
    TH0 = 0xFC; TL0 = 0x18;
    ET0 = 1; EA = 1; TR0 = 1;
}

// HÀM NH?P NHÁY KHI K?T THÚC 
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

// --- CHUONG TRÌNH CHÍNH ---
void main(void) {
    unsigned char i;
    timer0_init();
    uart_init();
    
    
    led_digit = 0;
    P1 = 0xFF; // Tat het  LED don

    uart_send_string("SYSTEM READY. SEND 1-9 TO START.\r\n");

    while(1) {
        // 1. che do nhan lenh tu UART
        if (RI && !is_running) {
            char c = uart_get_char();
            if (c > '0' && c <= '9') {
                led_digit = c - '0';
                P1 = led_pattern[led_digit];
                is_running = 1;
                ms_tick = 0;
                uart_send_string("COUNTDOWN STARTED...\r\n");
            } else {
                uart_send_string("INVALID INPUT!\r\n");
            }
        }

        // 2.che do chay xu ly dem nguoc
        if (is_running && ms_tick >= 1000) {
            ms_tick = 0; // Reset d?m ms
            
            if (led_digit > 0) {
                led_digit--; // Gi?m giá tr?
                P1 = led_pattern[led_digit]; // C?p nh?t LED don
            }

            // 3. KeT THÚC: khi ve 0
            if (led_digit == 0) {
                is_running = 0;
                uart_send_string("ALARM: FINISHED\r\n");
                alarm_blink(); // Hi?u ?ng nh?p nháy
            }
        }
    }
}