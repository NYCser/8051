#include <REGX51.H>

/* ========== LED 7 SEG BEGIN ========== */

#define SEGMENT_PORT P0
#define SELECT_PORT P2

#define SO_LED_7_HIEN_THI 8

unsigned char digit_patterns[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 
    0x6D, 0x7D, 0x07, 0x7F, 0x6F, 0x00
};

unsigned char gia_tri_hien_thi[SO_LED_7_HIEN_THI] = {
	10, 10, 10, 10,
	10, 10, 10, 10
};

unsigned int digit0, digit1, digit2, digit3;
unsigned char vi_tri_hien_thi = 0;

void hien_thi_7_doan(unsigned char vi_tri, unsigned char so);
void cap_nhat_gia_tri(void);
void cap_nhat_7_doan(void);

/* ========== LED 7 SEG END ========== */

/* ========== LED + BUTTON BEGIN ========== */

#define LED_PORT P1

sbit btn_a = P3^4;
sbit btn_b = P3^5;
sbit btn_c = P3^6;
sbit btn_d = P3^7;

bit flag_btn_a = 0;
bit flag_btn_b = 0;
bit flag_btn_c = 0;
bit flag_btn_d = 0;

void btn_polling_init(void);
void btn_polling_handle(void);

void btn_a_handler(void);
void btn_b_handler(void);
void btn_c_handler(void);
void btn_d_handler(void);

/* ========== LED + BUTTON END ========== */

void isr_init(void);

void main(void)
{
	LED_PORT = 0xFF;
	
	btn_polling_init();
	
	isr_init();
	
	while (1)
	{
		btn_polling_handle();
		
		if(flag_btn_a)
		{
			flag_btn_a = 0;
			btn_a_handler();
		}
		
		if(flag_btn_b)
		{
			flag_btn_b = 0;
			btn_b_handler();
		}
		
		if(flag_btn_c)
		{
			flag_btn_c = 0;
			btn_c_handler();
		}
		
		if(flag_btn_d)
		{
			flag_btn_d = 0;
			btn_d_handler();
		}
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

void timer0_isr(void) interrupt 1
{
	TH0 = 0xF8;
	TL0 = 0x30;
	
	cap_nhat_gia_tri();
	cap_nhat_7_doan();
}

/* ========== LED 7 SEGMENT FUNCTIONS ========== */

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

/* ========== BUTTON FUNCTIONS ========== */

void btn_polling_init(void)
{
	btn_a = 1;
	btn_b = 1;
	btn_c = 1;
	btn_d = 1;
}

void btn_polling_handle(void)
{
	if (btn_a == 0)
	{
		flag_btn_a = 1;
		while(btn_a == 0);
	}

	if (btn_b == 0)
	{
		flag_btn_b = 1;
		while(btn_b == 0);
	}

	if (btn_c == 0)
	{
		flag_btn_c = 1;
		while(btn_c == 0);
	}

	if (btn_d == 0)
	{
		flag_btn_d = 1;
		while(btn_d == 0);
	}
}

void btn_a_handler(void)
{
	P1_0 = !P1_0;
}

void btn_b_handler(void)
{
	P1_1 = !P1_1;
}

void btn_c_handler(void)
{
	P1_2 = !P1_2;
}

void btn_d_handler(void)
{
	P1_3 = !P1_3;
}