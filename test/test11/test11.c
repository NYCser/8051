/* chuong trinh nhap mat khau bang terminal
nhap mat khau bang nut bam
nut P3.2 tang so tu 0-9
nut p3.3 giam so tu 9 - 0
nut p3.4 ( tro ve vi tri truoc do nhap lai )
nut p3.5 thiet lap mat khau
luc dau se nhap mat khau 4 so vao 
*/


#include <REGX51.H>
// Mã LED 7 do?n 0-9
unsigned char seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};

// C?u hình mã khóa bí m?t: 1 - 2 - 3 - 4
unsigned char secret_code[4] = {1, 2, 3, 4};
unsigned char user_input[4];
unsigned char input_idx = 0;   // V? trí s? dang nh?p (0-3)
unsigned char current_num = 0; // Con s? dang ch?n (0-9)

bit is_unlocked = 0;
bit is_error = 0;
unsigned int timer_count = 0;
unsigned char blink_count = 0;

sbit BTN_RESET = P3^4;

// --- Hàm ch?n v? trí LED ---
void select_led(unsigned char pos) {
    // pos 0-3 tuong ?ng v?i v? trí LED trên thanh
    P2 = (P2 & 0xF0) | ((pos + 1) << 1) | 0x01;
}

void uart_init() {
    SCON = 0x50; TMOD &= 0x0F; TMOD |= 0x20; 
    TH1 = 0xFD; TR1 = 1; TI = 1;
}

void send_str(char *s) {
    while(*s) { while(!TI); TI = 0; SBUF = *s++; }
}

// --- Ng?t Ngoài 0: Ch?n s? (0-9) ---
void ext0_ISR(void) interrupt 0 {
    if (++current_num > 9) current_num = 0;
}

// --- Ng?t Ngoài 1: Xác nh?n s? (Enter) ---
void ext1_ISR(void) interrupt 2 {
    if (input_idx < 4) {
        user_input[input_idx] = current_num;
        input_idx++;
        current_num = 0; // Reset s? v? 0 cho v? trí ti?p theo
        
        if (input_idx == 4) { // Ðã nh?p d? 4 s?, ti?n hành ki?m tra
            unsigned char i;
            bit match = 1;
            for(i=0; i<4; i++) {
                if (user_input[i] != secret_code[i]) match = 0;
            }
            
            if (match) {
                is_unlocked = 1;
                send_str("ACCESS GRANTED\r\n");
            } else {
                is_error = 1;
                blink_count = 0;
                send_str("WRONG CODE - TRY AGAIN\r\n");
            }
        }
    }
}

// --- Ng?t Timer 0: Quét LED và Hi?u ?ng ---
void timer0_ISR(void) interrupt 1 {
    TH0 = 0xFC; TL0 = 0x18;
    timer_count++;

    // Hi?n th? LED 7 do?n: Hi?n s? dang ch?n t?i v? trí dang nh?p
    P0 = 0x00;
    if (input_idx < 4) {
        select_led(input_idx);
        P0 = seg_code[current_num];
    }

    // Ði?u khi?n LED don Port 1
    if (is_unlocked) {
        P1 = 0x00; // Sáng h?t (Active Low)
    } else if (is_error) {
        if (timer_count % 200 == 0) { // Ch?p t?t m?i 200ms
            P1 = ~P1;
            if (++blink_count > 6) { is_error = 0; input_idx = 0; P1 = 0xFF; }
        }
    } else {
        // Sáng s? lu?ng LED tuong ?ng v?i s? ký t? dã nh?p
        unsigned char pattern = 0xFF;
        unsigned char i;
        for(i=0; i<input_idx; i++) pattern <<= 1;
        P1 = pattern;
    }
}

void main(void) {
    TMOD |= 0x01; ET0 = 1;
    EX0 = 1; IT0 = 1; EX1 = 1; IT1 = 1;
    uart_init();
    EA = 1; TR0 = 1;

    send_str("SYSTEM LOCKED. ENTER 4-DIGIT CODE.\r\n");

    while(1) {
        if (BTN_RESET == 0) {
            unsigned int d;
            for(d=0; d<1000; d++);
            if (BTN_RESET == 0) {
                input_idx = 0; current_num = 0;
                is_unlocked = 0; is_error = 0;
                P1 = 0xFF;
                send_str("RESET DONE\r\n");
                while(BTN_RESET == 0);
            }
        }
    }
}