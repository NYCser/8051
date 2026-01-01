#include <REGX51.H>
#include <string.h>

// Mã LED 7 do?n (0-9)
unsigned char seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};

// Các tr?ng thái h? th?ng
#define MODE_IDLE  0
#define MODE_LEFT  1
#define MODE_RIGHT 2
#define MODE_BLINK 3

/*//unsigned char filled_mask = 0; // Luu các LED dã d?ng yên ? cu?i (1 là sáng)
//unsigned char run_limit = 8;   // Gi?i h?n bóng ch?y (gi?m d?n sau m?i l?n d?n xong)*/
unsigned char current_mode = MODE_IDLE;
unsigned char index = 0;        // V? trí LED hi?n t?i (0-7)
unsigned int ms_counter = 0;    // Bi?n d?m th?i gian
bit blink_state = 0;

// UART Buffer
char rx_buf[10];
unsigned char buf_idx = 0;

// Nút nh?n P3.4 (Nút nh?p nháy)
sbit BTN_BLINK = P3^4;

// --- Hàm ch?n v? trí LED (IC 74138) ---
void select_led(unsigned char pos) {
    P2 = (P2 & 0xF0) | (pos << 1) | 0x01;
}

// --- UART Functions ---
void uart_init() {
    SCON = 0x50; TMOD &= 0x0F; TMOD |= 0x20; 
    TH1 = 0xFD; TR1 = 1; TI = 1;
}

void send_str(char *s) {
    while(*s) { while(!TI); TI = 0; SBUF = *s++; }
}

// --- X? lý Ng?t Ngoài cho Nút b?m ---
void ext0_ISR(void) interrupt 0 { // P3.2 - D?ch trái sang ph?i
    current_mode = MODE_LEFT;
    index = 0;
    ms_counter = 0;
}

void ext1_ISR(void) interrupt 2 { // P3.3 - D?ch ph?i sang trái
    current_mode = MODE_RIGHT;
    index = 7;
    ms_counter = 0;
}

/*

void ext0_ISR(void) interrupt 0 {
    current_mode = MODE_LEFT;
    index = 0;
    ms_counter = 0;
    filled_mask = 0; // Reset sáng d?n
    run_limit = 8;   // Reset gi?i h?n
}

*/



// --- Ng?t Timer 0 (Qu?n lý th?i gian 1s và Quét LED) ---
void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC; TL0 = 0x18; // 1ms
    ms_counter++;

    // X? lý logic thay d?i sau m?i 1000ms (1 giây)
    if (ms_counter >= 1000) {
        ms_counter = 0;
        
        if (current_mode == MODE_LEFT) {
            if (++index > 7) index = 0;
        } 
        else if (current_mode == MODE_RIGHT) {
            if (index == 0) index = 7;
            else index--;
        }
        else if (current_mode == MODE_BLINK) {
            blink_state = !blink_state;
        }
    }
		
    // Hi?n th? LED
    P0 = 0x00; // Ch?ng lem
    if (current_mode == MODE_BLINK) {
        if (blink_state) {
            select_led(0); // Sáng t?i v? trí 0 khi nháy
            P0 = 0xFF;     // Sáng t?t c? thanh
            P1 = 0x00;     // Sáng t?t c? LED don
        } else {
            P1 = 0xFF;     // T?t t?t c?
        }
    } else if (current_mode != MODE_IDLE) {
        select_led(index);
        P0 = seg_code[index];
        P1 = ~(1 << index); // LED don sáng d?ch theo index
														// SANG DON 
				
    }
}

/*

// --- Ng?t Timer 0 ---
void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC; TL0 = 0x18; 
    ms_counter++;

    if (ms_counter >= 200) { // Gi?m xu?ng 200ms d? nhìn sáng d?n cho mu?t, 1000ms thì hoi ch?m
        ms_counter = 0;
        
        if (current_mode == MODE_LEFT) {
            index++; 
            // N?u bóng ch?y ch?m d?n gi?i h?n chua l?p d?y
            if (index >= run_limit) {
                filled_mask |= (1 << (run_limit - 1)); // Ch?t LED cu?i cùng l?i
                run_limit--; // Thu h?p kho?ng cách ch?y cho l?n sau
                index = 0;   // Reset bóng ch?y v? v? trí d?u
                
                if (run_limit == 0) { // N?u dã d?n d?y c? 8 bóng
                    filled_mask = 0;  // Reset d? ch?y l?i t? d?u
                    run_limit = 8;
                }
            }
        } 
        // ... các mode khác gi? nguyên ...
    }

    // --- Ph?n hi?n th? LED ---
    P0 = 0x00; 
    if (current_mode == MODE_BLINK) {
        // ... gi? nguyên ...
    } else if (current_mode == MODE_LEFT) {
        select_led(index);
        P0 = seg_code[index];
        
        // LOGIC SÁNG D?N: K?t h?p bóng dang ch?y và các bóng dã ch?t
        // M?ch Active Low nên dùng d?u ~
        P1 = ~(filled_mask | (1 << index)); 
    } else if (current_mode == MODE_RIGHT) {
        // N?u mu?n MODE_RIGHT cung sáng d?n thì làm tuong t? nhung d?o ngu?c bit
        select_led(index);
        P0 = seg_code[index];
        P1 = ~(1 << index); 
    }
}
*/		
		
		



// --- Hàm so sánh l?nh UART ---
void check_uart_cmd() {
    if (strcmp(rx_buf, "left") == 0) {
        current_mode = MODE_LEFT; index = 0;
    } else if (strcmp(rx_buf, "right") == 0) {
        current_mode = MODE_RIGHT; index = 7;
    } else if (strcmp(rx_buf, "nhap") == 0) {
        current_mode = MODE_BLINK;
    }
    // Xóa buffer sau khi x? lý
    memset(rx_buf, 0, sizeof(rx_buf));
    buf_idx = 0;
}

void main(void) {
    TMOD |= 0x01; ET0 = 1;
    EX0 = 1; IT0 = 1; // Ng?t P3.2
    EX1 = 1; IT1 = 1; // Ng?t P3.3
    uart_init();
    EA = 1; TR0 = 1;

    while(1) {
        // 1. Nh?n chu?i t? UART
        if (RI) {
            char c = SBUF; RI = 0;
            if (c == '\r' || c == '\n' || buf_idx > 8) {
                rx_buf[buf_idx] = '\0';
                check_uart_cmd();
            } else {
                rx_buf[buf_idx++] = c;
            }
        }

        // 2. Ki?m tra nút P3.4 (Nh?p nháy)
        if (BTN_BLINK == 0) {
            unsigned int i;
            for(i=0; i<1000; i++); // Debounce
            if (BTN_BLINK == 0) {
                current_mode = MODE_BLINK;
                while(BTN_BLINK == 0);
            }
        }
    }
}



