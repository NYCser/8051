#include <REGX51.H>

#define LED_PORT P1

/* ---------- BUTTON BEGIN ---------- */

#define DEBOUNCE_TIME 5  // 5 x 2ms = 10ms

sbit btn_a = P3^4;
sbit btn_b = P3^5;
sbit btn_c = P3^6;
sbit btn_d = P3^7;

// Trạng thái nút trước đó
bit btn_a_prev = 1;
bit btn_b_prev = 1;
bit btn_c_prev = 1;
bit btn_d_prev = 1;

// Trạng thái nút hiện tại (đã debounce)
bit btn_a_stable = 1;
bit btn_b_stable = 1;
bit btn_c_stable = 1;
bit btn_d_stable = 1;

// Biến đếm cho mỗi nút
unsigned char cnt_a = 0;
unsigned char cnt_b = 0;
unsigned char cnt_c = 0;
unsigned char cnt_d = 0;

void btn_init(void);
void btn_polling_handle(void);

/* ----------- BUTTON END ----------- */

void setup_isr(void);

void main(void)
{
	LED_PORT = 0xFF;
	
	btn_init();
	setup_isr();
    
	while (1)
	{
		btn_polling_handle();
	}
}

void btn_init(void)
{
	btn_a = 1;
	btn_b = 1;
	btn_c = 1;
	btn_d = 1;
}

void btn_polling_handle(void)
{
	// Phát hiện cạnh xuống (nhấn nút) - từ 1 xuống 0
	if (btn_a_prev == 1 && btn_a_stable == 0)
	{
		P1_0 = !P1_0;
	}
	btn_a_prev = btn_a_stable;
	
	if (btn_b_prev == 1 && btn_b_stable == 0)
	{
	P1_1 = !P1_1;
	}
	btn_b_prev = btn_b_stable;
	
	if (btn_c_prev == 1 && btn_c_stable == 0)
	{
		P1_2 = !P1_2;
	}
	btn_c_prev = btn_c_stable;
    
	if (btn_d_prev == 1 && btn_d_stable == 0)
	{
		P1_3 = !P1_3;
	}
	btn_d_prev = btn_d_stable;
}

void setup_isr(void)
{
	TMOD = 0x01;
	TH0 = 0xF8;
	TL0 = 0x30;
	ET0 = 1;
	EA = 1;
	TR0 = 1;
}

void timer0_isr(void) interrupt 1
{
	TH0 = 0xF8;
	TL0 = 0x30;
    
	// Debounce cho button A
	if (btn_a == 0)  // Nút đang được nhấn
	{
		if (cnt_a < DEBOUNCE_TIME)
		{
			cnt_a++;
		}
		else
		{
			btn_a_stable = 0;  // Xác nhận nút được nhấn
		}
	}
	else  // Nút không được nhấn
	{
		if (cnt_a > 0)
		{
			cnt_a--;
		}
		else
		{
			btn_a_stable = 1;  // Xác nhận nút được nhả
		}
	}
	
	// Debounce cho button B
	if (btn_b == 0)
	{
		if (cnt_b < DEBOUNCE_TIME)
		{
			cnt_b++;
		}
		else
		{
			btn_b_stable = 0;
		}
	}
	else
	{
		if (cnt_b > 0)
		{
			cnt_b--;
		}
		else
		{
			btn_b_stable = 1;
		}
	}
	
	// Debounce cho button C
	if (btn_c == 0)
	{
		if (cnt_c < DEBOUNCE_TIME)
		{
			cnt_c++;
		}
		else
		{
			btn_c_stable = 0;
		}
	}
	else
	{
		if (cnt_c > 0)
		{
			cnt_c--;
		}
		else
		{
			btn_c_stable = 1;
		}
	}
	
	// Debounce cho button D
	if (btn_d == 0)
	{
		if (cnt_d < DEBOUNCE_TIME)
		{
			cnt_d++;
		}
		else
		{
			btn_d_stable = 0;
		}
	}
	else
	{
		if (cnt_d > 0)
		{
			cnt_d--;
		}
		else
		{
			btn_d_stable = 1;
		}
	}
}