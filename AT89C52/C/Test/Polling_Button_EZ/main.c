#include <REGX51.H>

#define LED_PORT P1

/* ---------- BUTTON BEGIN ---------- */

sbit btn_a = P3^4;
sbit btn_b = P3^5;
sbit btn_c = P3^6;
sbit btn_d = P3^7;

bit flag_btn_a = 0;
bit flag_btn_b = 0;
bit flag_btn_c = 0;
bit flag_btn_d = 0;

void btn_polling_init(void);

void btn_polling_handle(void );

void btn_a_handler(void);
void btn_b_handler(void);
void btn_c_handler(void);
void btn_d_handler(void);

/* ----------- BUTTON END ----------- */

void main(void)
{
	LED_PORT = 0xFF;
	
	btn_polling_init();
	
	while (1)
	{
		btn_polling_handle ();
		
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