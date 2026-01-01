
/*do xe ma chuong trinh bi loi roi
chi do duoc 1 lan*/


#include <REGX51.H>
#include <string.h>

// Ð?nh nghia mã LED 7 do?n (0-8, n, F)
unsigned char seg_code[] = {0x00, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x37, 0x71};

unsigned char parking_map = 0x00; // Bit 1 là có xe, 0 là tr?ng
unsigned char current_select = 0; // V? trí dang ch?n (1-8)
unsigned int ms_counter = 0;
bit blink_bit = 0;
char rx_buf[10];
unsigned char rx_idx = 0;

sbit BTN_CONFIRM = P3^4;

// --- Giao ti?p UART ---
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

// --- Ng?t Ngoài 0: Quét h? th?ng (INT0) ---
void ext0_ISR(void) interrupt 0 {
    send_str("Scanning sensors...\r\n");
    // Logic quét có th? thêm hi?u ?ng ch?y LED ? dây
}

// --- Ng?t Ngoài 1: Ch?n v? trí (INT1) ---
void ext1_ISR(void) interrupt 2 {
    if (++current_select > 8) current_select = 1;
}

// --- Ng?t Timer 0: Qu?n lý hi?n th? và Nh?p nháy ---
void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC; TL0 = 0x18; // 1ms
    ms_counter++;
    if (ms_counter >= 300) {
        blink_bit = !blink_bit;
        ms_counter = 0;
    }

    // 1. Hi?n th? LED don (P1)
    // K?t h?p gi?a xe dã d? (parking_map) và xe dang ch?n (nh?p nháy)
    if (current_select > 0 && blink_bit) {
        P1 = ~(parking_map | (1 << (current_select - 1)));
    } else {
        P1 = ~parking_map;
    }

    // 2. Hi?n th? LED 7 do?n
    P0 = 0x00;
    if (parking_map == 0xFF) {
        select_7seg(0); P0 = seg_code[10]; // Hi?n ch? F (Full)
    } else if (current_select > 0) {
        select_7seg(current_select); P0 = seg_code[current_select];
    } else {
        select_7seg(0); P0 = seg_code[9];  // Hi?n ch? n (None)
    }
}

// --- X? lý l?nh t? UART ---
void process_uart() {
    if (strcmp(rx_buf, "status") == 0) {
        unsigned char i, count = 0;
        for(i=0; i<8; i++) if(!((parking_map >> i) & 1)) count++;
        send_str("Empty slots: ");
        SBUF = count + '0'; while(!TI); TI = 0;
        send_str("\r\n");
    } else if (strcmp(rx_buf, "clear") == 0) {
        parking_map = 0x00;
        send_str("Parking cleared!\r\n");
    }
    memset(rx_buf, 0, 10); rx_idx = 0;
}

void main(void) {
    TMOD |= 0x01; ET0 = 1;
    EX0 = 1; IT0 = 1; EX1 = 1; IT1 = 1;
    uart_init();
    EA = 1; TR0 = 1;

    while(1) {
        // Nút Xác nh?n d? xe
        if (BTN_CONFIRM == 0) {
            unsigned int j; for(j=0; j<1000; j++);
            if (BTN_CONFIRM == 0) {
                if (current_select > 0) {
                    parking_map |= (1 << (current_select - 1));
                    send_str("Parked at position ");
                    SBUF = current_select + '0'; while(!TI); TI = 0;
                    send_str("\r\n");
                    current_select = 0;
                }
                while(BTN_CONFIRM == 0);
            }
        }

        // Nh?n d? li?u UART
        if (RI) {
            char c = SBUF; RI = 0;
            if (c == '\r' || c == '\n') process_uart();
            else if (rx_idx < 9) rx_buf[rx_idx++] = c;
        }
    }
}