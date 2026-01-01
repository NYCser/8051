#include <REGX51.H>
#include <string.h> 
#include <stdio.h> 
#include <stdlib.h> 

// Dinh nghia cac che do
#define MODE_IDLE 0
#define MODE_1    1
#define MODE_2    2
#define MODE_3		3
#define MODE_4		4
#define MODE_5		5

// Khai bao bien toan cuc
unsigned char seg_code[] = {0x3F, 0x06, 0x5B, 0x4F, 0x66,};
unsigned int ms_tick = 0;     
unsigned int speed_val = 2000;   
char rx_buf[12];
unsigned char buf_idx = 0;
unsigned char current_mode = MODE_IDLE;


unsigned char led_buf[4] = {0,0,0,1};
bit is_stopped = 0;   
// Dinh nghia cac chan ket noi
sbit led1 = P1^0;
sbit led2 = P1^1;
sbit led3 = P1^2;
sbit led4 = P1^3;
sbit led5 = P1^4;
sbit leddon = P1^7;

sbit BTN1 = P3^1;
sbit BTN2 = P3^4;
sbit BTN3 = P3^5;
sbit BTN4 = P3^6;
sbit BTN5 = P3^7;

// Ham tre ms
void delay_ms(unsigned int ms) {
    unsigned int i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 123; j++);
}
void select_digit(unsigned char d)
				{
				// x?a 3 bit P2.2, P2.3, P2.4
				P2 &= ~(0x1C);      // 0001 1100

				// ghi gi? tr? m?i v?o 3 bit d?
				P2 |= (d << 2);    // d dua v?o v? tr? A,B,C
				}
void update_display(unsigned int speed_val){
    unsigned int tmp = speed_val;

    led_buf[3] = tmp / 1000;      // h?ng ng?n
    tmp %= 1000;
    led_buf[2] = tmp / 100;       // h?ng tram
    tmp %= 100;
    led_buf[1] = tmp / 10;        // h?ng ch?c
    led_buf[0] = tmp % 10;        // h?ng don v?
}
				
// Khoi tao UART: 9600 baud (voi thach anh 11.0592MHz)
void uart_init() {
    SCON = 0x50; // Che do 1, cho phep nhan
    TMOD &= 0x0F; 
    TMOD |= 0x20; // Timer 1 che do 2 (8-bit auto)
    TH1 = 0xFD;   // Baudrate 9600
    TR1 = 1;      // Chay Timer 1
    TI = 1;       // San sang gui
}

// Gui chuoi qua UART
void send_str(char *s) {
    while(*s) { 
        while(!TI); 
        TI = 0; 
        SBUF = *s++; 
    }
}

void update_status() {
    send_str("\r\n--- TRANG THAI THIET BI ---\r\n");
    
    send_str("LED 1: "); send_str(led1 ? "OFF" : "ON "); send_str(" | ");
    send_str("LED 2: "); send_str(led2 ? "OFF" : "ON "); send_str("\r\n");
    
    send_str("LED 3: "); send_str(led3 ? "OFF" : "ON "); send_str(" | ");
    send_str("LED 4: "); send_str(led4 ? "OFF" : "ON "); send_str("\r\n");
    
    send_str("\r\n---------------------------\r\n");
}


// Ngat ngoai 0: Tang chu ky (cham lai)
void ext0_ISR(void) interrupt 0 {
    speed_val += 500;
		update_display(speed_val);
		
}

// Ngat ngoai 1: Giam chu ky (nhanh len)
void ext1_ISR(void) interrupt 2 {
    if(speed_val > 500) speed_val -= 500;
		update_display(speed_val);
}

// Kiem tra lenh tu UART
void check_uart_cmd() {
    // Dung strstr de tim cum tu (on dinh hon strcmp)
    if (strstr(rx_buf, "1on2off3off") != NULL) {
        current_mode = MODE_1;
        led1 = 0;led2 = 1;led3 = 1;
        
    } 
    else if (strstr(rx_buf, "1on2on3on") != NULL) {
        current_mode = MODE_2;
        led1 = 0; 
				led2 = 0;
				led3 = 0;
        
    } 
		else if (strstr(rx_buf, "1off2on3off") != NULL) {
        current_mode = MODE_3;
        led1 = 1; // Tat LED
				led2 = 0;
				led3 = 1;
       	
    }
		else if (strstr(rx_buf, "1off2off3off") != NULL) {
        current_mode = MODE_4;
        led1 = 1; // Tat LED
				led2 = 1;
				led3 = 1;
        
    } 
		
		else if (strstr(rx_buf, "M0") != NULL) {
        current_mode = MODE_4;
        led1 = 1; // Tat LED
				led2 = 1;
				led3 = 1;
				is_stopped != is_stopped ;

        
    } 
		
    update_status();
    // Reset buffer de nhan lenh moi
    memset(rx_buf, 0, sizeof(rx_buf));
    buf_idx = 0;
}

// Ngat Timer 0: Dao trang thai LED don theo speed_val
void timer0_ISR(void) interrupt 1 {
		static unsigned char d = 0 ;
    TH0 = 0xFC; 
    TL0 = 0x18; // Nap gia tri cho 1ms
		 // led 7 doan duoc chon de sang
    ms_tick++;
    
    if(ms_tick >= speed_val){
        ms_tick = 0;
        leddon = !leddon; // Dao trang thai LED don P1.7
    }
		if (is_stopped) P1 = 0xFF; // T?t h?t
    
	
		select_digit(d);
				// xuat gia tri 7 doan ra P0 
				P0 = seg_code[ led_buf[d]] ;			
				d++ ; 
				if (d >= 4 )  d = 0 ;
}



void main(void) {
    // Thiet lap Timer 0 che do 1 (16-bit)
    TMOD &= 0xF0; 
    TMOD |= 0x01; 
    ET0 = 1;      // Cho phep ngat Timer 0
    
    // Thiet lap Ngat ngoai
    EX0 = 1; IT0 = 1; 
    EX1 = 1; IT1 = 1;
    
    uart_init();
    EA = 1;       // Cho phep ngat toan cuc
    TR0 = 1;      // Chay Timer 0
		send_str("He thong san sang...\r\n");
		send_str("lenh dieu khien\r\n");
		send_str("batledx\r\n");
		send_str("tatledx\r\n");
		update_status();
    while(1) {
        // Nhan du lieu tu UART
        if (RI) {
            char c = SBUF; 
            RI = 0;
            // Neu nhan ky tu xuong dong hoac day buffer
            if (c == '\r' || c == '\n' || buf_idx >= 12) {
                if(buf_idx > 0) {
                    rx_buf[buf_idx] = '\0';
                    check_uart_cmd();
                }
            } else {
                rx_buf[buf_idx++] = c;
            }
        }
        
        // Quet nut bam (Manual Control)
        if(BTN1 == 0){
            delay_ms(20); // Chong rung
            if(BTN1 == 0){
                led1 = !led1;
                while(BTN1 == 0); // Cho nha nut
            }
        }         
        
        if(BTN2 == 0){
            delay_ms(20);
            if(BTN2 == 0){
                led2 = !led2;
                while(BTN2 == 0);
            }
        }       
        
        if( led1 == 0&& led2 == 0){
					led3 = 0;
				}
				else{
					led3 = 1;
				}
    }
}