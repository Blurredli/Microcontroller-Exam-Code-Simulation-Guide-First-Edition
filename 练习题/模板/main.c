#include <REGX52.H>

sbit WaveOut = P1^0;
unsigned char cnt = 0;

void timer1_init()
{
	TMOD &= 0x0f;
	TMOD |= 0x20;
	TH1 = -250;
	TL1 = -250;		// 500us (6MHz)
	
	ET1 = 1;
	TR1 = 1;
	EA = 1;
}

void main()
{
	timer1_init();
	while(1);
}

void timer1_ISR() interrupt 3
{
	if (cnt++ >= 5) cnt = 0;
	// if (++cnt >= 6) cnt = 0;
	WaveOut = (cnt < 2) ? 1 : 0; 
}

//#include <reg51.h>

//sbit WaveOut = P1^0;
//unsigned char phase_cnt = 0;

//void timer1_init() {
//    TMOD &= 0x0F;    // 定时器1方式2
//    TMOD |= 0x20;
//    TH1 = -250;      // 500μs中断（6MHz）
//    TL1 = -250;
//    ET1 = 1;         // 允许定时器1中断
//    TR1 = 1;         // 启动定时器
//    EA = 1;          // 开总中断
//}

//void main() {
//    timer1_init();
//    while(1);
//}

//void timer1_isr() interrupt 3 {
//    if(++phase_cnt >= 6) phase_cnt = 0;
//    WaveOut = (phase_cnt < 2) ? 1 : 0; // 1ms高, 2ms低
//}

