#include <REGX51.H>
#include <string.h>

/* ================= LED (ACTIVE LOW) ================= */
sbit LED0 = P1^0;
sbit LED1 = P1^1;
sbit LED2 = P1^2;
sbit LED3 = P1^3;
sbit LED4 = P1^4;
sbit LED5 = P1^5;

/* ================= BUTTON ================= */
sbit BTN0 = P3^0;
sbit BTN1 = P3^1;
// P3.2, P3.3 dùng ng?t ngoài -> b?
sbit BTN2 = P3^4;
sbit BTN3 = P3^5;
sbit BTN4 = P3^6;
sbit BTN5 = P3^7;

#define SEGMENT_PORT P0
#define SELECT_PORT  P2

/* ================= UART ================= */
#define UART_BUF_SIZE 16
char uart_buf[UART_BUF_SIZE];
unsigned char uart_idx = 0;
bit uart_ready = 0;

/* ===== FLAG BÁO LED THAY Ð?I ===== */
bit led_changed = 0;

unsigned char digit_patterns[] = {
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F  // 9
};

unsigned char led7seg[8] = {0};
unsigned char seg_index = 0;

void ISR_Timer0(void) interrupt 1 {
    TH0 = 0xF8;     // ~2ms
    TL0 = 0x30;

    SELECT_PORT = (seg_index << 2);
    SEGMENT_PORT = digit_patterns[led7seg[seg_index]];

    seg_index++;
    seg_index &= 0x07;
}

void setup_led7seg_timer0_2ms(void) {
    SEGMENT_PORT = 0x00;
    seg_index = 0;

    TMOD &= 0xF0;
    TMOD |= 0x01;   // Timer0 mode 1

    TH0 = 0xF8;
    TL0 = 0x30;

    ET0 = 1;
    TR0 = 1;
}

void update_led7seg_count(void) {
    unsigned char on = 0;

    if (LED0 == 0) on++;
    if (LED1 == 0) on++;
    if (LED2 == 0) on++;
    if (LED3 == 0) on++;
    if (LED4 == 0) on++;
    if (LED5 == 0) on++;

    led7seg[0] = on;        // digit 0: LED sáng
    led7seg[1] = 6 - on;    // digit 1: LED t?t
}

/* ================= DELAY ================= */
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 123; j++);
}

/* ================= UART INIT ================= */
void UART_Init(void) {
    SCON = 0x50;      // UART mode 1, REN=1
    TMOD &= 0x0F;
    TMOD |= 0x20;     // Timer1 mode 2
    TH1 = 0xFD;       // 9600 baud @11.0592MHz
    TL1 = 0xFD;
    TR1 = 1;
    TI = 1;
    ES = 1;
    EA = 1;
}

/* ================= UART SEND ================= */
void UART_SendChar(char c) {
    while (!TI);
    TI = 0;
    SBUF = c;
}

void UART_SendString(char *s) {
    while (*s) UART_SendChar(*s++);
}

/* ================= UART ISR ================= */
void UART_ISR(void) interrupt 4 {
    char c;

    if (RI) {
        RI = 0;
        c = SBUF;

        if (c == '\r' || c == '\n') {            
            uart_buf[uart_idx] = '\0';
            uart_idx = 0;
            uart_ready = 1;
        } else if (uart_idx < UART_BUF_SIZE - 1) {
            uart_buf[uart_idx++] = c;
        }
    }
}

/* ================= LED CONTROL ================= */
void led_all_on(void) {
    LED0 = LED1 = LED2 = LED3 = LED4 = LED5 = 0; // ON
}

void led_all_off(void) {
    LED0 = LED1 = LED2 = LED3 = LED4 = LED5 = 1; // OFF
}

void set_led_by_uart(char *s) {
    unsigned char i;

    for (i = 0; s[i] != '\0'; i++) {
        switch (s[i]) {
            case '1': LED0 = !LED0; break;
            case '2': LED1 = !LED1; break;
            case '3': LED2 = !LED2; break;
            case '4': LED3 = !LED3; break;
            case '5': LED4 = !LED4; break;
            case '6': LED5 = !LED5; break;
        }
    }
}

/* ================= SEND LED STATUS ================= */
void UART_SendLedStatus(void) {
    UART_SendString("\r\nLED STATUS:\r\n");

    UART_SendString("LED1: ");
    UART_SendString(LED0 == 0 ? "ON\r\n" : "OFF\r\n");

    UART_SendString("LED2: ");
    UART_SendString(LED1 == 0 ? "ON\r\n" : "OFF\r\n");

    UART_SendString("LED3: ");
    UART_SendString(LED2 == 0 ? "ON\r\n" : "OFF\r\n");

    UART_SendString("LED4: ");
    UART_SendString(LED3 == 0 ? "ON\r\n" : "OFF\r\n");

    UART_SendString("LED5: ");
    UART_SendString(LED4 == 0 ? "ON\r\n" : "OFF\r\n");

    UART_SendString("LED6: ");
    UART_SendString(LED5 == 0 ? "ON\r\n" : "OFF\r\n");
}

/* ================= MAIN ================= */
void main() {
    P1 = 0xFF;        
    UART_Init();
		setup_led7seg_timer0_2ms();
		update_led7seg_count(); 
    UART_SendLedStatus();

    while (1) {

        /* ===== BUTTON TOGGLE ===== */
        if (BTN0 == 0) { delay_ms(5); if (BTN0 == 0) { LED0 = !LED0; led_changed = 1; while (BTN0 == 0); } }
        if (BTN1 == 0) { delay_ms(5); if (BTN1 == 0) { LED1 = !LED1; led_changed = 1; while (BTN1 == 0); } }
        if (BTN2 == 0) { delay_ms(5); if (BTN2 == 0) { LED2 = !LED2; led_changed = 1; while (BTN2 == 0); } }
        if (BTN3 == 0) { delay_ms(5); if (BTN3 == 0) { LED3 = !LED3; led_changed = 1; while (BTN3 == 0); } }
        if (BTN4 == 0) { delay_ms(5); if (BTN4 == 0) { LED4 = !LED4; led_changed = 1; while (BTN4 == 0); } }
        if (BTN5 == 0) { delay_ms(5); if (BTN5 == 0) { LED5 = !LED5; led_changed = 1; while (BTN5 == 0); } }

        /* ===== UART COMMAND ===== */
        if (uart_ready) {

            if (strcmp(uart_buf, "on") == 0) {
                led_all_on();
            }
            else if (strcmp(uart_buf, "reset") == 0) {
                led_all_off();
            }
            else {
                set_led_by_uart(uart_buf);  
            }

            uart_ready = 0;
            led_changed = 1;
        }

        /* ===== AUTO UPDATE UART ===== */
        if (led_changed) {
            UART_SendLedStatus();
						update_led7seg_count();
            led_changed = 0;
        }
    }
}
