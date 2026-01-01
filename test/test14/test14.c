
/*thay doi duoc speed cho den va hien thi speed tren led voi nut p3.3 co bao tren terminal
thay doi trang thai led ( them dich, sang don tu phai sang trai va blink)chay voi nut p3.2 co bao tren terminal
dung trang thai den tai thoi diem do khi an nut p3.4 va 
an lai thi no se tiep tuc trang thai ngay luc do (gui phan hoi cho terminal)*/

#include <REGX51.H>
#include <string.h>

// Mã LED 7 do?n: 1, 2, 3, 4, H (index 4)
unsigned char seg_code[] = {0x06, 0x5B, 0x4F, 0x66, 0x76}; 

unsigned char speed_lv = 0;       // 0-3 (tuong ?ng S1-S4)
unsigned int speed_vals[] = {800, 400, 200, 50}; 
bit display_mode = 0;             // 0: Tích luy, 1: Ðon di?m
bit system_run = 1;               // Tr?ng thái ch?y/d?ng
unsigned char step = 0;           // Bu?c hi?n t?i (0-7)
unsigned int ms_count = 0;
char rx_buf[10];
unsigned char rx_idx = 0;

sbit BTN_ALARM = P3^4;

// --- UART --- 
void uart_init() {
    SCON = 0x50; TMOD &= 0x0F; TMOD |= 0x20; 
    TH1 = 0xFD; TR1 = 1; TI = 1;
}

void send_str(char *s) {
    while(*s) { while(!TI); TI = 0; SBUF = *s++; }
}

void select_7seg(unsigned char pos) {
    P2 = (P2 & 0xF0) | (pos << 1) | 0x01;
}

// --- Ng?t Ngoài 0: Ð?i ch? d? LED (Tích luy / Ðon di?m) ---
void ext0_ISR(void) interrupt 0 {
    display_mode = !display_mode;
    send_str("Mode Switched\r\n");
}

// --- Ng?t Ngoài 1: Ð?i t?c d? (INT1) ---
void ext1_ISR(void) interrupt 2 {
    if (++speed_lv > 3) speed_lv = 0;
    send_str("Speed Updated\r\n");
}

// --- Ng?t Timer 0: Qu?n lý nh?p dây chuy?n ---
void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC; TL0 = 0x18; // 1ms
    
    if (system_run) {
        ms_count++;
        if (ms_count >= speed_vals[speed_lv]) {
            ms_count = 0;
            if (++step > 7) step = 0;
        }

        // Hi?n th? LED don P1
        if (display_mode == 0) 
            P1 = ~(0xFF >> (7 - step)); // Sáng tích luy (t? P1.0)
        else 
            P1 = ~(1 << step);          // Sáng don di?m
            
        // Hi?n th? 7 do?n
        P0 = 0x00; 
        select_7seg(1);
        P0 = seg_code[speed_lv];
    } else {
        // Tr?ng thái STOP
        P1 = 0xFF; // T?t h?t LED don
        P0 = 0x00;
        select_7seg(1);
        P0 = seg_code[4]; // Hi?n ch? H
    }
}

// --- X? lý l?nh UART ph?c t?p ---
void handle_uart() {
    if (strncmp(rx_buf, "set", 3) == 0) {
        unsigned char val = rx_buf[4] - '1'; // L?y s? sau ch? 'set '
        if (val <= 3) speed_lv = val;
        system_run = 1;
        send_str("Command Executed\r\n");
    } else if (strcmp(rx_buf, "stop") == 0) {
        system_run = 0;
        send_str("System Halted\r\n");
    }
    memset(rx_buf, 0, 10); rx_idx = 0;
}

void main(void) {
    TMOD |= 0x01; ET0 = 1;
    EX0 = 1; IT0 = 1; EX1 = 1; IT1 = 1;
    uart_init();
    EA = 1; TR0 = 1;

    while(1) {
        // Nút Alarm (P3.4) - D?ng/Ch?y th? công
        if (BTN_ALARM == 0) {
            unsigned int i; for(i=0; i<1000; i++);
            if (BTN_ALARM == 0) {
                system_run = !system_run;
                while(BTN_ALARM == 0);
            }
        }

        // Nh?n UART
        if (RI) {
            char c = SBUF; RI = 0;
            if (c == '\r' || c == '\n') handle_uart();
            else if (rx_idx < 9) rx_buf[rx_idx++] = c;
        }
    }
}