#include <REGX51.H>

/* --------- LED 7 SEG BEGIN -------- */
#define SEGMENT_PORT P0
#define SELECT_PORT P2

#define SO_LED_7_HIEN_THI 8

unsigned char digit_patterns[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x00
};

unsigned char gia_tri_hien_thi[SO_LED_7_HIEN_THI] = {
	10, 10, 10, 10,
	10, 10, 10 ,10
};

unsigned int digit0, digit1, digit2, digit3;

unsigned char vi_tri_hien_thi = 0;

void hien_thi_7_doan(unsigned char vi_tri, unsigned char so);

void cap_nhat_gia_tri(void);

/* ---------- LED 7 SEG END --------- */

void isr_init(void);

void main(void)
{
	isr_init();
	
	while(1)
	{

	}
}

void isr_init(void)
{
	// Init timer0_isr
	TMOD = 0x01;
	
	// 2ms
	TH0 = 0xF8;
	TL0 = 0x30;
	ET0 = 1;

	// Enable All 
	EA = 1;
	
	// Start timer
	TR0 = 1;
}

void hien_thi_7_doan(unsigned char vi_tri, unsigned char so)
{
    SELECT_PORT = (SELECT_PORT & 0xE3) | (vi_tri << 2);
    
    SEGMENT_PORT = digit_patterns[so];
}

void cap_nhat_gia_tri(void)
{
	digit0 = 0; 
	digit1 = 1;
	digit2 = 2;
	digit3 = 3;
	
	gia_tri_hien_thi[3] = digit0;
	gia_tri_hien_thi[2] = digit1;
	gia_tri_hien_thi[1] = digit2;
	gia_tri_hien_thi[0] = digit3;
}

void cap_nhat_7_doan(void)
{
	hien_thi_7_doan(vi_tri_hien_thi, gia_tri_hien_thi[vi_tri_hien_thi]);
	
	vi_tri_hien_thi++;
	
	if (vi_tri_hien_thi >= SO_LED_7_HIEN_THI)
	{
		vi_tri_hien_thi = 0;
	}
}

void timer0_isr(void) interrupt 1
{
	TH0 = 0xF8;
	TL0 = 0x30;
	
	cap_nhat_gia_tri();
	
	cap_nhat_7_doan();
}
