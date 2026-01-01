
/* 6 nut dieu khien 6 led(polling) 
+ 2 nut (ext0, ext1) 1 nut tang speed,
1 nut giam speed va speed co hien thi len led 7 doan */

#include <REGX51.H>
// Mã LED 7 do?n (0-9)
unsigned char seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};

// Bi?n tr?ng thái
unsigned char mode = 1;        // Ch? d?: 1, 2, 3
unsigned int speed_val = 500;  // T?c d? (ms): 200, 500, 1000
bit is_stopped = 0;            // Tr?ng thái d?ng
unsigned char led_idx = 0;     // V? trí LED don hi?n t?i
unsigned int ms_tick = 0;      // Ð?m mili giây trong Timer
bit blink_state = 0;

sbit BTN_STOP = P3^4;

// --- Hàm b? tr? ---
void select_led(unsigned char pos) {
    P2 = (P2 & 0xF0) | (pos << 1) | 0x01;
}

void uart_init() {
    SCON = 0x50; TMOD &= 0x0F; TMOD |= 0x20; 
    TH1 = 0xFD; TR1 = 1; TI = 1;
}

void send_str(char *s) {
    while(*s) { while(!TI); TI = 0; SBUF = *s++; }
}

// --- Ng?t Ngoài 0: Ð?i Ch? d? ---
void ext0_ISR(void) interrupt 0 {
    if (++mode > 3) mode = 1;
    led_idx = (mode == 2) ? 7 : 0; // Reset v? trí LED tùy mode
    send_str("CHANGE MODE\r\n");
}

// --- Ng?t Ngoài 1: Ð?i T?c d? ---
void ext1_ISR(void) interrupt 2 {
    if (speed_val == 200) speed_val = 500;
    else if (speed_val == 500) speed_val = 1000;
    else speed_val = 200;
    send_str("CHANGE SPEED\r\n");
}

// --- Ng?t Timer 0: Quét LED và X? lý th?i gian ---
void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC; TL0 = 0x18; // 1ms
    
    if (!is_stopped) {
        ms_tick++;
        if (ms_tick >= speed_val) {
            ms_tick = 0;
            // X? lý hi?u ?ng LED don
            if (mode == 1) { // Sáng du?i trái -> ph?i
                if (++led_idx > 7) led_idx = 0;
            } 
            else if (mode == 2) { // Sáng du?i ph?i -> trái
                if (led_idx == 0) led_idx = 7;
                else led_idx--;
            }
            else if (mode == 3) { // Nh?p nháy
                blink_state = !blink_state;
            }
        }
    }

    // Hi?n th? LED 7 do?n (V? trí s? 'mode')
    P0 = 0x00; 
    select_led(mode); 
    P0 = seg_code[mode];

    // Hi?n th? LED don (Port 1)
    if (is_stopped) P1 = 0xFF; // T?t h?t
    else {
        if (mode == 3) P1 = blink_state ? 0x00 : 0xFF;
        else P1 = ~(1 << led_idx);
    }
}

void main(void) {
    TMOD |= 0x01; ET0 = 1;
    EX0 = 1; IT0 = 1; // Ng?t INT0 (P3.2)
    EX1 = 1; IT1 = 1; // Ng?t INT1 (P3.3)
    uart_init();
    EA = 1; TR0 = 1;

    send_str("CONTROLLER READY\r\n");

    while(1) {
        // Ki?m tra nút STOP (P3.4)
        if (BTN_STOP == 0) {
            unsigned int i;
            for(i=0; i<1000; i++); // Debounce
            if (BTN_STOP == 0) {
                is_stopped = !is_stopped;
                send_str(is_stopped ? "STOPPED\r\n" : "RESUMED\r\n");
                while(BTN_STOP == 0);
            }
        }
        
        // Ki?m tra l?nh UART (N?u có)
        if (RI) {
            char c = SBUF; RI = 0;
            if (c == 'R' || c == 'r') { // Reset h? th?ng qua UART
                mode = 1; speed_val = 500; is_stopped = 0;
                send_str("SYSTEM RESET\r\n");
            }
        }
    }
}