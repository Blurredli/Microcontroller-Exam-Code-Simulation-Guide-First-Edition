#include <reg51.h>

#define uchar unsigned char

sbit KEY = P3^2;      // 外部中断0管脚（按键）
uchar led_state = 0xFE;  // 初始为P1.0亮（其余灭）
bit direction = 0;       // 0表示左到右，1表示右到左

// 延时函数，约1ms @12MHz
void delay_ms(unsigned int ms) 
{
    unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 123; j++);
}

// 外部中断0服务程序（按键切换方向）
void int0_isr(void) interrupt 0 
{
    direction = ~direction;  // 方向翻转
}

// 外部中断初始化
void int0_init() {
    IT0 = 1;   // 设置为下降沿触发
    EX0 = 1;   // 允许外部中断0
    EA = 1;    // 全局中断开
}

void main() {
    P1 = 0x00;     // 全部点亮
    delay_ms(1000); // 延时使之可见

    int0_init();   // 初始化外部中断
    led_state = 0xFE;

    while(1) {
        P1 = led_state;
        delay_ms(300); // 人眼可见速度

        if(direction == 0) {
            led_state = (led_state << 1) | 0x01; // 向左移
            if(led_state == 0xFF) led_state = 0xFE;
        } 
		else 
		{
            led_state = (led_state >> 1) | 0x80; // 向右移
            if(led_state == 0xFF) led_state = 0x7F;
        }
    }
}
//#include <reg51.h>

//#define LED_PORT P1

//unsigned char direction = 0; // 0:左→右, 1:右→左
//unsigned char led_index = 0;

//void delay(unsigned int ms) {
//    unsigned int i, j;
//    for(i = 0; i < ms; i++)
//        for(j = 0; j < 123; j++);
//}

//void timer0_init() {
//    TMOD &= 0xF0;    // 定时器0方式1
//    TMOD |= 0x01;
//    TH0 = (65536 - 25000) / 256;      // 50ms定时初值（6MHz）
//    TL0 = (65536 - 25000) % 256;
//    ET0 = 1;         // 允许定时器0中断
//    TR0 = 1;         // 启动定时器
//}

//void int0_init() {
//    IT0 = 1;         // 下降沿触发
//    EX0 = 1;         // 允许外部中断0
//    EA = 1;          // 开总中断
//}

//void main() {
//    LED_PORT = 0x00; // 所有LED亮
//    delay(1000);     // 保持1秒
//    LED_PORT = 0xFF; // 关闭所有LED
//    
//    timer0_init();
//    int0_init();
//    
//    LED_PORT = ~(0x01 << led_index); // 初始第一个灯亮
//    
//    while(1);
//}

//void timer0_isr() interrupt 1 {
//    static unsigned int count = 0;
//    TH0 = (65536 - 25000) / 256;      // 50ms定时初值（6MHz）
//    TL0 = (65536 - 25000) % 256;
//    
//    if(++count >= 10) { // 500ms触发
//        count = 0;
//        // 更新LED位置
//        if(direction == 0) {
//            led_index = (led_index + 1) % 8;
//        } else {
//            led_index = (led_index - 1 + 8) % 8;
//        }
//        LED_PORT = ~(0x01 << led_index);
//    }
//}

//void int0_isr() interrupt 0 {
//    direction = !direction; // 切换方向
//}
