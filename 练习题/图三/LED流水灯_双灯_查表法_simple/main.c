#include <reg51.h>

// 定义LED显示模式数组（双灯亮模式）
const unsigned char led_patterns[] = 
{
    0xFC,  // 1111 1100 - D1,D2亮
    0xF3,  // 1111 0011 - D3,D4亮
    0xCF,  // 1100 1111 - D5,D6亮
    0x3F   // 0011 1111 - D7,D8亮
};
// 定义LED显示模式数组（单灯亮模式）
const unsigned char led_patterns_single [] = 
{
    0xFE,  // 1111 1110 - 只有 D1 亮
    0xFD,  // 1111 1101 - 只有 D2 亮
    0xFB,  // 1111 1011 - 只有 D3 亮
    0xF7,  // 1111 0111 - 只有 D4 亮
    0xEF,  // 1110 1111 - 只有 D5 亮
    0xDF,  // 1101 1111 - 只有 D6 亮
    0xBF,  // 1011 1111 - 只有 D7 亮
    0x7F   // 0111 1111 - 只有 D8 亮
};


#define PATTERNS_COUNT 4

bit running = 1;          // 运行状态标志 (1:运行, 0:停止)
unsigned char state = 0;  // 当前流水状态

// 延时函数（@12MHz）
void delay_ms(unsigned int ms) 
{
    unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 123; j++);
}

// 初始化外部中断0
void int0_init() 
{
    IT0 = 1;   // 设置为下降沿触发
    EX0 = 1;   // 允许外部中断0
    EA = 1;    // 全局中断开
}

// 外部中断0服务程序（按键处理）
void int0_isr() interrupt 0 
{
    delay_ms(20);  // 简单消抖
    if(INT0 == 0)  // 确认按键仍被按下
    {
        running = !running;  // 切换运行状态
        
        if(running) 
		{
            P1 = led_patterns[state];  // 恢复时显示当前状态
        } 
		else 
		{
            P1 = 0xFF;  // 停止时熄灭所有LED
        }
    }
    // 等待按键释放
    while(INT0 == 0);  // 等待按键释放
}

void main() 
{
    // 初始化外部中断
    int0_init();
    
    // 上电后D1,D2亮（500ms）
    P1 = led_patterns[0]; // D1,D2亮
    delay_ms(500);
    
    // 主循环
    while(1) 
	{
        if(running) 
		{
            // 更新状态并切换LED
            state = (state - 1) % PATTERNS_COUNT; // 循环状态
            P1 = led_patterns[state]; // 查表输出LED状态
        }
        
        // 延时500ms（人眼可见）
        delay_ms(500);
    }
}
