
#include < REGX51.h> 
#include < string.h> 
#include < stdio.h> 
#include < stdlib.h> 
unsigned char flag = 0;
unsigned char rx_buf[20];
unsigned int size_rx = 20; // sizeof(rx_buf);
unsigned char buffer_index = 0;
unsigned char recvData;
unsigned int ms_tick = 0 ; 	
unsigned int value ; 
unsigned char update = 0  ; 
unsigned int T = 2000 ;
const unsigned char code led_pattern[9] = {
    0xFF, //0
    0xFE, //1
    0xFC, //2
    0xF8, //3
    0xF0, //4
    0xE0, //5
    0xC0, //6
    0x80, //7
    0x00  //8
};

unsigned char seg_code[10] = {
    0x3F,0x06,0x5B,0x4F,0x66,
    0x6D,0x7D,0x07,0x7F,0x6F
		};
		
unsigned char led_buf[4] = {0,0,0,2};  // m?c d?nh hi?n th? 1000ms

sbit nguon = P1^7 ; 
bit state = 1 ; 

bit flag_1 = 0 ; 
bit flag_2 = 0 ; 
bit flag_3 = 0 ; 
bit last_btn1 = 1;
bit last_btn2 = 1;
bit last_btn3 = 1; 

sbit den = P1^0 ; 
sbit quat = P1^1 ; 
sbit may_lanh = P1^2 ; 

// khoi nut nhan //////////////////
	
bit read_btn1()
{
	bit now = P3_3;
	if (last_btn1 == 1 && now == 0)
	{
		last_btn1 = 0;
		return 1;
	}
	if (now == 1)
		last_btn1 = 1;
	return 0;
}

bit read_btn2()
{
	bit now = P3_4;
	if (last_btn2 == 1 && now == 0)
	{
		last_btn2 = 0;
		return 1;
	}
	if (now == 1)
		last_btn2 = 1;
	return 0;
}

bit read_btn3(){
    bit now = P3_5;
    if(last_btn3 == 1 && now == 0){
        last_btn3 = 0;
        return 1;
    }
    if(now == 1) last_btn3 = 1;
    return 0;
}

// khoi led 7 doan//////////////////////

void timer0_init (void) ;
		void select_digit(unsigned char d ) ;	
		// khoi hien thi led 7 doan 


		
		// khoi tao timer0 
void timer0_init (void) {
				TMOD |= 0x01 ; 
				TH0 = 0xFC ; 
				TL0 = 0x18 ; 
				ET0 = 1 ; 
				EA = 1 ; 
				TR0 = 1 ; 
		}
		
		// ham chon led 7 doan thong qua P1 ; 
void select_digit(unsigned char d)
				{
				// x?a 3 bit P2.2, P2.3, P2.4
				P2 &= ~(0x1C);      // 0001 1100

				// ghi gi? tr? m?i v?o 3 bit d?
				P2 |= (d << 2);    // d dua v?o v? tr? A,B,C
				}

		// ham interrupt_timer0 de quet led 
void interrupt_timer0 (void) interrupt 1 {
				static unsigned char d = 0 ; // led 7 doan duoc chon de sang 
				
				TH0 = 0xFC ; 
				TL0 = 0x18 ; 
				
				ms_tick++ ; 
			
				select_digit(d);
				// xuat gia tri 7 doan ra P0 
				P0 = seg_code[ led_buf[d]] ;
				d++ ; 
				if (d >= 4 )  d = 0 ; 
		
		}
/////////////// khoi input serial////////////////////////

void uart_init(void)
{
	SCON = 0x50; // UART mode 1
	TMOD &= 0x0F;
	TMOD |= 0x20; // Timer1 mode 2
	TH1 = 0xFD;	  // 9600 baud (11.0592MHz)
	TL1 = 0xFD;
	TR1 = 1;

	ES = 1;
	EA = 1;
	TI = 1;
}

char uart_get_char(void)
{
	while (!RI)
		;
	RI = 0;
	return SBUF;
}

void uart_send_char(char c)
{
	while (!TI)
		;
	TI = 0;
	SBUF = c;
}

void uart_send_string(char *s)
{
	while (*s)
	{
		uart_send_char(*s++);
	}
}
// Ham nhan mot chuoi voi kich thuoc co dinh
void uart_get_string(char *buffer, unsigned int max_length)
{
	unsigned int i = 0;
	char c;

	do
	{
		c = uart_get_char(); // nhan mot ky tu
		if (c == '\r')
		{					  // neu la enter thi ket thuc
			buffer[i] = '\0'; // them ky tu ket thuc chuoi
			break;
		}
		else
		{
			buffer[i++] = c; // luu ky tu vao buffer
		}

	} while (i < max_length - 1); // dam bao con mot byte cho ky tu '\0'

	// neu buffer day ma chua gap enter
	if (i == max_length - 1)
	{
		buffer[i] = '\0';
	}
}

// ham nhan 1 chuoi cho den khi gap ky tu ket thuc
void uart_get_string_until(char *buffer, unsigned int max_length, char end_char)
{
	unsigned int i = 0;
	char c;

	do
	{
		c = uart_get_char();
		if (c == end_char)
		{
			buffer[i] = '\0';
			break;
		}
		else
		{
			buffer[i++] = c;
		}
	} while (i < max_length - 1);

	// neu buffer day ma chua gap ky tu ket thuc
	if (i == max_length - 1)
	{
		buffer[i] = '\0';
	}
}

// Ham truyen mot so nguyen dang chuoi

void uart_send_int(int num)
{
	char buffer[7];
	sprintf(buffer, "%d", num);
	uart_send_string(buffer);
}
/////////

void uart_isr(void) interrupt 4
{
	if (RI)
	{
		RI = 0;
		recvData = SBUF;
		if (recvData == '\n' || recvData == '\r')
		{
			rx_buf[buffer_index] = '\0';
			flag = 1;
			buffer_index = 0;
		}
		else if (buffer_index < size_rx)
		{
			rx_buf[buffer_index++] = recvData;
		}
		else
		{
			memset(rx_buf, 0, size_rx - 1);
			rx_buf[size_rx] = '\0';
			uart_send_string("\r\nERROR\r\n");
		}
	}
}


/////////////////////////////////////////////

// ham update led 7 doan buffer 

void update_display(unsigned int T){
    unsigned int tmp = T;

    led_buf[3] = tmp / 1000;      // h?ng ng?n
    tmp %= 1000;
    led_buf[2] = tmp / 100;       // h?ng tram
    tmp %= 100;
    led_buf[1] = tmp / 10;        // h?ng ch?c
    led_buf[0] = tmp % 10;        // h?ng don v?
}

/// khoi led


///////////////////////////////////

void led_don(void)
{
	if (state == 1)
	{
		if (ms_tick >= T / 2)
		{
			state = 0;
			ms_tick = 0;
			
			return;
		}
		nguon = 0;
		
	}
	else
	{
		if (ms_tick >= T / 2)
		{
			state = 1;
			ms_tick = 0;
			
			return;
		}
		nguon = 1 ;
			
	}
}

///////////

	void terminal (void ) {
			value = atoi(rx_buf) ; 
			T = value ; 
		}

/////////


	
	void main (void) {
		
			timer0_init() ; 
			uart_init() ; 
			uart_send_string("Den = OFF") ;
			uart_send_string("\rQuat = OFF") ;
			uart_send_string("\rMay_lanh = OFF") ;
			uart_send_string("\r") ; 
			den = 1 ; 
			quat = 1 ; 
			may_lanh = 1 ; 
		
			while (1) {
					if (flag) {
							flag = 0 ; 
							terminal() ;
						}
					led_don(); 
					update_display(T) ; 
					if (read_btn1()) {
						update = 1 ; 
						if (flag_1 == 0){
								den = 0 ; 
								}
						else {
							den = 1 ; 
							}
								flag_1 = ~flag_1 ; 
						}
					if (read_btn2()) {
					update = 1 ;
							if (flag_2 == 0 ) {
									quat = 0 ; 
								}
							else {
									quat = 1 ; 
								}
							flag_2 = ~flag_2 ; 
						}
					
					if (read_btn3()) {
						update = 1 ;
							if (flag_3 == 0 ) {
									may_lanh = 0 ; 
								}
							else {
								may_lanh = 1 ; 
								}
							flag_3 = ~flag_3 ; 
							
						}
					
				if (update) {
						update = 0 ; 
						uart_send_string("\r") ; 
						uart_send_string("\rTrang thai thay doi tiep theo ") ; 
						if (den == 0 ){
								uart_send_string("\rDen = ON") ; 
							}
						else {
								uart_send_string("\rDen = OFF") ;
							}
						
						if (quat == 0 ){
								uart_send_string("\rQuat = ON") ; 
							}
						else {
								uart_send_string("\rQuat = OFF") ;
							}
						
						if (may_lanh == 0 ){
								uart_send_string("\rMay_Lanh = ON") ; 
							}
						else {
								uart_send_string("\rMay_Lanh = OFF") ;
							}
					
					}
					
					
					
				
				}
		
		}