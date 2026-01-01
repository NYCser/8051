#include <REGX51.H>

#define SEGMENT_PORT P0
#define SELECT_PORT P2
#define SO_LED_7_HIEN_THI 8

unsigned char digit_patterns[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x00
};

unsigned char hour = 12;
unsigned char minute = 30;
unsigned char second = 0;

unsigned int dem_1s = 0;
unsigned char vi_tri_hien_thi = 0;

unsigned char gia_tri_hien_thi[SO_LED_7_HIEN_THI] = {
	0, 0, 10, // Giây: 00
	0, 3, 10,	// Phut: 30
	2, 1   		// Gio: 12
};

void init_isr(void);
void hien_thi_7_doan(unsigned char vi_tri, unsigned char so);
void cap_nhat_hien_thi(void);
void tang_thoi_gian(void);

void main(void)
{
	init_isr();
    
	while (1)
	{

	}
}

void init_isr(void)
{
	TMOD = 0x01;
	
	// 2ms
	TH0 = 0xF8;
	TL0 = 0x30;
	
	ET0 = 1;
	EA = 1; 
	TR0 = 1;  
}

void hien_thi_7_doan(unsigned char vi_tri, unsigned char so)
{

	SELECT_PORT = (SELECT_PORT & 0xE3) | (vi_tri << 2);
    
	SEGMENT_PORT = digit_patterns[so];
}

void cap_nhat_hien_thi(void)
{
	gia_tri_hien_thi[7] = hour / 10;
	gia_tri_hien_thi[6] = hour % 10;
	
	gia_tri_hien_thi[4] = minute / 10;
	gia_tri_hien_thi[3] = minute % 10;
	
	gia_tri_hien_thi[1] = second / 10;
	gia_tri_hien_thi[0] = second % 10;
}

void tang_thoi_gian(void)
{
	second++;
	
	if (second >= 60)
	{
		second = 0;
		minute++;
		
		if (minute >= 60)
		{
			minute = 0;
			hour++;
			
			if (hour >= 24)
			{
				hour = 0;
			}
		}
	}
	
	cap_nhat_hien_thi();
}

void timer0_isr(void) interrupt 1
{
	TH0 = 0xF8;
	TL0 = 0x30;
  
	hien_thi_7_doan(vi_tri_hien_thi, gia_tri_hien_thi[vi_tri_hien_thi]);
    
	vi_tri_hien_thi++;
	if (vi_tri_hien_thi >= SO_LED_7_HIEN_THI)
	{
		vi_tri_hien_thi = 0;
	}
    
	dem_1s++;
	if (dem_1s >= 500)
	{
		dem_1s = 0;
		tang_thoi_gian();
	}
}