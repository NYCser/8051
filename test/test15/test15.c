#include <REGX51.H>
#include <stdio.h>
#include <string.h>


#define SEGMENT_PORT P0 
#define SELECT_PORT P2
#define SEG_DIGITS 4  

sbit LED0 = P1^0;
sbit LED1 = P1^1;

unsigned char digit_patterns[] = {
  0x3F, 0x06, 0x5B, 0x4F, 0x66,
  0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

volatile unsigned char led7seg[SEG_DIGITS];
volatile unsigned char seg_index = 0;
volatile unsigned char led_count = 0;
volatile char uart_buf[3];
volatile unsigned char uart_idx = 0;

volatile int timer0 = 20;
volatile int timer1 = 10;
volatile unsigned int flag0 = 0;
volatile unsigned int flag1 = 0;
volatile int data0 = 20;
volatile int data1 = 10;
volatile unsigned int ms_div = 0;
volatile unsigned char scan_div = 0;

void UART_Init() {
	SCON = 0x50;
	TMOD &= 0x0F;
	TMOD |= 0x20;
	TH1 = 0xFD;
	TL1 = 0xFD;
	TR1 = 1;
	TI = 1;
	ES = 1;
	EA = 1;
}

void setupTimer0(void) {
	TMOD &= 0xF0;
	TMOD |= 0x01;   // Timer0 mode 1 (16-bit)
	TH0 = 0xFC;
	TL0 = 0x18;
	ET0 = 1;
	TR0 = 1;
	EA  = 1;
}

// ================= API =================
void seg_set(unsigned char pos, unsigned char value) {
    if (pos >= SEG_DIGITS) return;
    if (value > 9) value = 0;
    led7seg[pos] = value;
}


void setupLed() {
	LED0 = 1;
	LED1 = 1;
}

void setupInterrupt() {
	IT0 = 1;
	IT1 = 1;
	EX0 = 1;
	EX1 = 1;
	P3_2 = 1;
	P3_3 = 1;
}


// ================= TIMER0 ISR =================
void timer0_isr(void) interrupt 1 {
    TH0 = 0xFC;
    TL0 = 0x18;

    scan_div++;
    if (scan_div >= 2) {
        scan_div = 0;

        SELECT_PORT = 0x00;
        SELECT_PORT = (seg_index << 2);
        SEGMENT_PORT = digit_patterns[led7seg[seg_index]];

        seg_index++;
        if (seg_index >= SEG_DIGITS)
            seg_index = 0;
    }

    ms_div++;
    if (ms_div >= 100) {   // 100ms = 0.1s
        ms_div = 0;

        if (timer0 > 0) timer0--;
        if (timer1 > 0) timer1--;

        if (timer0 == 0) flag0 = 1;
        if (timer1 == 0) flag1 = 1;
    }
}

void external0_isr(void) interrupt 0 {
    if (data0 < 50) data0 += 5;
    if (data1 < 50) data1 += 5;
		LED0 = 0;
    LED1 = 0;
		timer0 = data0;
    timer1 = data1;
    flag0 = 0;
    flag1 = 0;
}

void external1_isr(void) interrupt 2 {
    if (data0 > 10) data0 -= 5;
    if (data1 > 10) data1 -= 5;
		LED0 = 0;
    LED1 = 0;
		timer0 = data0;
    timer1 = data1;
    flag0 = 0;
    flag1 = 0;
}

void display_period_both(unsigned int d0, unsigned int d1) {
    seg_set(3, d0 / 10);   
		seg_set(2, d0 % 10);   
		seg_set(1, d1 / 10);   
		seg_set(0, d1 % 10);  
}

void seg_init(void) {
    unsigned char i;
    for (i = 0; i < SEG_DIGITS; i++)
        led7seg[i] = 0;
}

void uart_isr(void) interrupt 4 {
    char c;

    if (RI) {
        RI = 0;
        c = SBUF;

        if (c >= '0' && c <= '9') {
            if (uart_idx < 3) {
                uart_buf[uart_idx++] = c;
            }

            if (uart_idx == 3) {
                unsigned int val;

                val = (uart_buf[1] - '0') * 10 + (uart_buf[2] - '0');

                if (uart_buf[0] == '0') {
                    data0 = val;
                    timer0 = data0;
                    LED0 = 0;
                    flag0 = 0;
                }
                else if (uart_buf[0] == '1') {
                    data1 = val;
                    timer1 = data1;
                    LED1 = 0;
                    flag1 = 0;
                }

                uart_idx = 0; 
            }
        }
        else {
            uart_idx = 0; 
        }
				if (TI) {
					TI = 0;  
			}	
    }
}


void main() {
	setupInterrupt();
	setupTimer0();
	UART_Init();
	seg_init();
	setupLed();
	
	while (1) {
		display_period_both(data0, data1);
		if (flag0) {
			LED0 = !LED0;
			timer0 = data0;
			flag0 = 0;

		};
		if (flag1) {
			LED1 = !LED1;
			timer1 = data1;
			flag1 = 0;

		};
	}
}