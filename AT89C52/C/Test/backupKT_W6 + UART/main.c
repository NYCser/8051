#include <REGX51.H>

/* Private defines */
#define SEGMENT_PORT P0
#define SELECT_PORT P2

#define LED_PORT P1
#define SO_LED_7_HIEN_THI 8

/* Private variables */
unsigned char digit_patterns[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x00
};

unsigned char sang_trai_phai[] = {
	0xFF, // 11111111
	0xFE, // 11111110
	0xFC, // 11111100
	0xF8, // 11111000
	0xF0, // 11110000
	0xE0, // 11100000
	0xC0, // 11000000
	0x80, // 10000000
	0x00	// 00000000
};

unsigned char tat_phai_trai[] = {
	0x00,	// 00000000
	0x80, // 10000000
	0xC0, // 11000000
	0xE0, // 11100000
	0xF0, // 11110000
	0xF8, // 11111000
	0xFC, // 11111100
	0xFE, // 11111110
	0xFF	// 11111111
};

unsigned char blink[] = {
	0x00,	// 00000000 
	0xFF, // 11111111
};

unsigned int check_mode;

unsigned int dem_200ms = 0;

unsigned int trang_thai_led = 0;

unsigned int button_counter = 0;

unsigned char vi_tri_hien_thi = 0;

unsigned char gia_tri_hien_thi[SO_LED_7_HIEN_THI] = {
	10, 10, 10, 10,
	10, 10, 10 ,10};

unsigned char mode_0_che_do_hien_tai = 1;
unsigned char mode_0_dem_vong = 0;  
	
bit cap_nhat_led = 0;
	
volatile bit flag_rx;
volatile unsigned char recvData;

void UART_SendChar(char c);
	
void UART_SendString(char *str);

void init_isr(void);

void hien_thi_7_doan(unsigned char vi_tri, unsigned char so);
	
unsigned char dem_bit_0(unsigned char byte_value);

void main(void)
{
	unsigned char so_led;
	
	init_isr();
    
	while (1)
	{
		if (flag_rx)
		{
			flag_rx =0;
			
			check_mode = recvData;
			
			if (check_mode >= '0' && check_mode <= '3')
			{
				button_counter = check_mode - '0';
			}
			
			if (check_mode == '0')
			{
				UART_SendString("Che do 0\r\n");
			}
			else if (check_mode == '1')
			{
				UART_SendString("Che do 1\r\n");
			}
			else if (check_mode == '2')
			{
				UART_SendString("Che do 2\r\n");
			}			
			else if (check_mode == '3')
			{
				UART_SendString("Che do 3\r\n");
			}
			else
			{
				UART_SendString("Nhap lai\r\n");
			}
		}
		
		if (cap_nhat_led)
		{
			if (button_counter == 1)
			{
				LED_PORT = sang_trai_phai[trang_thai_led];
			}
			else if (button_counter == 2)
			{
				LED_PORT = tat_phai_trai[trang_thai_led];
			}
			else if (button_counter == 3)
			{
				LED_PORT = blink[trang_thai_led];
			}
			else
			{
				if (mode_0_che_do_hien_tai == 1)
				{
					LED_PORT = sang_trai_phai[trang_thai_led];
				}
				else if (mode_0_che_do_hien_tai == 2)
				{
					LED_PORT = tat_phai_trai[trang_thai_led];
				}
				else if (mode_0_che_do_hien_tai == 3)
				{
					LED_PORT = blink[trang_thai_led];
				}
			}
			
			so_led = dem_bit_0(LED_PORT);
			gia_tri_hien_thi[7] = so_led;
			
			cap_nhat_led = 0;
		}
	}
}

void init_isr(void)
{
	// Init button_isr
	IT0 = 1;
	EX0 = 1;
	P3_2 = 1;
	
	// Init timer_isr
	TMOD = 0x01;
	
	//2ms
	TH0 = 0xF8;
	TL0 = 0x30;
	ET0 = 1;
	
	// Init Uart
	SCON = 0x50;

	TMOD &= 0x0F;
	TMOD |= 0x20;
	TH1 = 0xFD;
	TL1 = 0xFD;
	
	TI = 1;
	ES = 1;
	
	// Enable all
	EA = 1;
	
	TR0 = 1;
	TR1 = 1;
}

void UART_SendChar(char c)
{
	while (!TI);
	TI = 0;
	SBUF = c;
}

void UART_SendString(char *str)
{
	while (*str)
	{
		UART_SendChar(*str);
		str++;
	}
}

void hien_thi_7_doan(unsigned char vi_tri, unsigned char so)
{
    SELECT_PORT = (SELECT_PORT & 0xE3) | (vi_tri << 2);
    
    SEGMENT_PORT = digit_patterns[so];
}

unsigned char dem_bit_0(unsigned char byte_value)
{
	unsigned char count = 0;
    
	//byte_value &= 0xE3;  // 0xE3 = 1110 0011
	
	while (byte_value)
	{
		byte_value &= (byte_value - 1);  
		count++;
	}
    
	return (8 - count);
}

void button0_isr(void) interrupt 0
{
	button_counter += 1;
	if (button_counter == 4)
	{
		button_counter = 0;
	}
	
	mode_0_che_do_hien_tai = 1;
	mode_0_dem_vong = 0;
	
	trang_thai_led = 0;
	dem_200ms = 0;
}

void timer0_isr(void) interrupt 1
{
	// 2ms
	TH0 = 0xF8;
	TL0 = 0x30;
  
	gia_tri_hien_thi[0] = button_counter;
	hien_thi_7_doan(vi_tri_hien_thi, gia_tri_hien_thi[vi_tri_hien_thi]);
    
	vi_tri_hien_thi++;
	
	if (vi_tri_hien_thi >= SO_LED_7_HIEN_THI)
	{
		vi_tri_hien_thi = 0;
	}
    
	dem_200ms++;
	
	if (dem_200ms >= 100)
	{
		dem_200ms = 0;
		trang_thai_led += 1;
		
		if (button_counter == 0)
		{
			if (mode_0_che_do_hien_tai == 1 || mode_0_che_do_hien_tai == 2)
			{
				if (trang_thai_led >= 9)
				{
					trang_thai_led = 0;
					mode_0_dem_vong += 1;
					
					if (mode_0_dem_vong >= 8)
					{
						mode_0_dem_vong = 0;
						mode_0_che_do_hien_tai += 1;
					}
				}
			}
			
			else if (mode_0_che_do_hien_tai == 3)
			{

				if (trang_thai_led >= 2)
				{
					trang_thai_led = 0;
					mode_0_dem_vong += 1;
					
					if (mode_0_dem_vong >= 8)
					{
						mode_0_dem_vong = 0;
						mode_0_che_do_hien_tai = 1;
					}
				}
			}
		}
		
		else if (button_counter == 3)
		{
			if (trang_thai_led >= 2)
			{
				trang_thai_led = 0;
			}
		}		
		
		else
		{
			if (trang_thai_led >= 9)
			{
				trang_thai_led = 0;
			}
		}

		cap_nhat_led = 1;
  }
}

void UART_ISR(void) interrupt 4
{
	if (RI)
	{
		RI = 0;
		recvData = SBUF;
		flag_rx = 1;
	}
}
