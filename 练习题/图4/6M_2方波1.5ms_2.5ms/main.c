#include <reg51.h>

sbit WaveOut = P1^0;
unsigned char phase_cnt = 0;

void timer1_init() {
    TMOD &= 0x0F;    // 定时器1方式2
    TMOD |= 0x20;
    TH1 = -250;      // 500μs中断（6MHz）
    TL1 = -250;
    ET1 = 1;         // 允许定时器1中断
    TR1 = 1;         // 启动定时器
    EA = 1;          // 开总中断
}

void main() {
    timer1_init();
    while(1);
}

void timer1_isr() interrupt 3 {
    if(++phase_cnt >= 8) phase_cnt = 0;
	//	if (cnt++ >= 7) cnt = 0;
    WaveOut = (phase_cnt < 3) ? 1 : 0; // 1.5ms高, 2.5ms低
}

