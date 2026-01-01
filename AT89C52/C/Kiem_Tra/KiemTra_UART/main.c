#include <REGX51.H>

#define SEGMENT_PORT P0
#define SELECT_PORT P2

#define LED_PORT P1
#define SO_LED_7_HIEN_THI 8

/* Private variables */
unsigned char digit_patterns[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x00
};

unsigned char gia_tri_hien_thi[SO_LED_7_HIEN_THI] = {
	10, 10, 10, 10,
	10, 10, 10 ,10
};

unsigned char led_hien_thi[] = {
	0xFE, // 1111_1110
	0xFF	// 1111_1111
};

unsigned int digit1, digit2, digit3, digit4;

unsigned char vi_tri_hien_thi = 0;

unsigned int dem_100ms = 0;

unsigned int dem_treo = 0;

unsigned int trang_thai = 0;

bit trang_thai_treo;

void settup_isr();

void hien_thi_7_doan(unsigned char vi_tri, unsigned char so);

void cap_nhat_T(void);

unsigned int T = 1000;

unsigned int T_Treo = 500;

void main(void)
{
	P1 = 0xFF; // OFF ALL
	
	settup_isr();
	cap_nhat_T();
	
	while (1)
	{
		if (trang_thai_treo)
		{
			LED_PORT = led_hien_thi[0];
		}
		else
		{
			LED_PORT = led_hien_thi[trang_thai];
		}
	}
}

void settup_isr()
{
	// Ngat nut nha
	IT0 = 1;
	IT1 = 1;
	
	EX0 = 1;
	EX1 = 1;
	
	// Init timer_isr
	TMOD = 0x11;
	
	//2ms
	TH0 = 0xF8;
	TL0 = 0x30;
	ET0 = 1;
	
	//2ms
	TH1 = 0xF8;
	TL1 = 0x30;
	ET1 = 1;
	
	// Cho phep tat ca
	EA = 1;
	
	// Start timer
	TR0 = 1;
	TR1 = 1;
}

void hien_thi_7_doan(unsigned char vi_tri, unsigned char so)
{
    SELECT_PORT = (SELECT_PORT & 0xE3) | (vi_tri << 2);
    
    SEGMENT_PORT = digit_patterns[so];
}

void cap_nhat_T(void)
{
	digit1 = (T / 1000) % 10; 
	digit2 = (T / 100) % 10;
	digit3 = (T / 10) % 10;
	digit4 = (T / 1) % 10;
}

void button0_isr(void) interrupt 0
{
	trang_thai_treo = 1;
	dem_treo = 0;
}

void button1_isr(void) interrupt 2
{
	T_Treo += 250;
	if (T_Treo == 1250)
	{
		T_Treo = 250;
	}
	
	T += 500;
	if (T == 2500)
	{
		T = 500;
	}
	cap_nhat_T();
}

void timer0_isr(void) interrupt 1
{
	// 2ms
	TH0 = 0xF8;
	TL0 = 0x30;
  
	gia_tri_hien_thi[3] = digit1;
	gia_tri_hien_thi[2] = digit2;
	gia_tri_hien_thi[1] = digit3;
	gia_tri_hien_thi[0] = digit4;
	
	hien_thi_7_doan(vi_tri_hien_thi, gia_tri_hien_thi[vi_tri_hien_thi]);
    
	vi_tri_hien_thi++;
	
	if (vi_tri_hien_thi >= SO_LED_7_HIEN_THI)
	{
		vi_tri_hien_thi = 0;
	}
}

void timer1_isr(void) interrupt 3
{
	// 2ms
	TH1 = 0xF8;
	TL1 = 0x30;
  
	dem_100ms++;
	
	if (dem_100ms >= 50)
	{
		dem_100ms = 0;
		
		trang_thai++;
		
		if (trang_thai == 2)
		{
			trang_thai = 0;
		}
	}
	
	dem_treo++;
	
	if (dem_treo >= T_Treo)
	{
		dem_treo = 0;
		
		if (trang_thai_treo)
		{
			trang_thai_treo = 0;
		}
	}
}