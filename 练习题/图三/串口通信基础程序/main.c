///*************查询方式***************/
//#include <reg51.h>

//#define FOSC 11059200UL // 晶振频率11.0592MHz
//#define BAUD 9600       // 波特率9600bps
//#define SMOD 1         // 波特率倍增控制（0或1）

//#if SMOD == 1
//    #define TIMER_RELOAD (256 - 2 * (FOSC/12/32/BAUD))
//#else
//    #define TIMER_RELOAD (256 - (FOSC/12/32/BAUD))
//#endif

//// 初始化串口
//void uart_init() {
//    // 设置波特率发生器
//    TMOD &= 0x0F;      // 清零定时器1模式
//    TMOD |= 0x20;      // 设置定时器1为8位自动重装模式
//    TH1 = TIMER_RELOAD; // 波特率常数
//    TL1 = TIMER_RELOAD; // 初始值
//    TR1 = 1;           // 启动定时器1
//    
//    // 设置串口模式
//    SCON = 0x50;       // 模式1 (8位UART), 允许接收
//    PCON |= 0x80;      // 设置SMOD=1(波特率倍增)
//}

//// 发送一个字符
//void uart_send_char(const char c) {
//    SBUF = c;          // 写入发送缓冲区
//    while(!TI);        // 等待发送完成 		等待TI变成1
//    TI = 0;            // 清除发送标志
//}

//// 发送字符串
//void uart_send_string(const char *str) {
//    while(*str) {
//        uart_send_char(*str++); // 发送每个字符
//    }
//}

//// 接收一个字符
//char uart_receive_char() {
//    while(!RI);        // 等待接收完成		等待RI变成1
//    RI = 0;            // 清除接收标志
//    return SBUF;       // 返回接收到的字符
//}

//// 主函数
//void main() {
//    // 初始化串口
//    uart_init();
//    
//    // 上电发送"Hello!"
//    uart_send_string("Hello!");
//    
//    while(1) {
//        char received = uart_receive_char(); // 接收字符
//        
//        // 判断字符并回复
//        if(received == 'K') {
//            uart_send_string("YES");
//        } else {
//            uart_send_string("NO");
//        }
//    }
//}


#include <REGX52.H>

#define FOSC 11059200UL
#define BAUD 9600
#define SMOD 1

#if SMOD == 1
	#define TIMER_RELOAD (256 - 2 * (FOSC/12/32/BAUD))
#else
	#define TIMER_RELOAD (256 - (FOSC/12/32/BAUD))
#endif

volatile char received_char = 0;
volatile bit new_data_received = 0;
volatile bit ready_to_send = 1;

void uart_init()
{
	TMOD &= 0x0F;
	TMOD |= 0x20;
	
	TH1 = TIMER_RELOAD;
	TL1 = TIMER_RELOAD;
	
	TR1 = 1;
	
	SCON = 0x50;
	PCON |= 0x80;
	
	ES = 1;
	EA = 1;
}

void send_char(const char c)
{
	while(!ready_to_send);
	ready_to_send = 0;
	SBUF = c;
}

void send_str(const char *str)
{
	while(*str)
	{
		send_char(*str++);
	}
}

void uart_ISR() interrupt 4
{
	if (RI)
	{
		RI = 0;
		received_char = SBUF;
		new_data_received = 1;
	}
	if (TI)
	{
		TI = 0;
		ready_to_send = 1;
	}
}

void main()
{
	uart_init();
	
	send_str("Hello!");
	
	while (1)
	{
		if (new_data_received)
		{
			new_data_received = 0; //!!!!!!!!
			if(received_char == 'K')
			{
				send_str("YES\n\r");
			}
			else
			{
				send_str("NO\n\r");
			}
		}
	}
}

///**************中断方式************************/
//#include <reg51.h>

//#define FOSC 11059200UL // 晶振频率11.0592MHz
//#define BAUD 9600       // 波特率9600bps
//#define SMOD 1

//#if SMOD == 1
//    #define TIMER_RELOAD (256 - 2 * (FOSC/12/32/BAUD))
//#else
//    #define TIMER_RELOAD (256 - (FOSC/12/32/BAUD))
//#endif

//// 共享变量
//volatile char received_char = 0;    // 接收到的字符
//volatile bit new_data_received = 0;  // 新数据接收标志
//volatile bit ready_to_send = 1;     // 发送准备标志

//// 初始化串口（中断方式）
//void uart_init() {
//    // 设置波特率发生器
//    TMOD &= 0x0F;       // 清零定时器1模式
//    TMOD |= 0x20;       // 设置定时器1为8位自动重装模式
//    TH1 = TIMER_RELOAD;         // 11.0592MHz晶振下9600bps (250)
//    TL1 = TIMER_RELOAD;         // 初始值
//    TR1 = 1;            // 启动定时器1
//    
//    // 设置串口
//    SCON = 0x50;        // 模式1 (8位UART), 允许接收
//    PCON |= 0x80;       // 设置SMOD=1(波特率倍增)
//    
//    // 允许串口中断
//    ES = 1;             // 允许串口中断
//    EA = 1;             // 开启全局中断
//}

//// 发送一个字符（中断方式）
//void uart_send_char(char c) 
//{
//    while(!ready_to_send); // 等待发送准备就绪
//    ready_to_send = 0;     // 清除发送准备标志
//    SBUF = c;             // 启动发送
//}

//// 发送字符串（中断方式）
//void uart_send_string(const char *str) 
//{
//    while(*str) 
//	{
//        uart_send_char(*str++); // 发送每个字符
//    }
//}

//// 串口中断服务程序
//void uart_isr() interrupt 4 
//{
//    if(RI) 
//	{                    // 接收中断
//        RI = 0;                 // 清除接收标志
//        received_char = SBUF;    // 保存接收到的字符
//        new_data_received = 1;   // 设置新数据标志
//    }
//    if(TI) 
//	{                    // 发送中断
//        TI = 0;                 // 清除发送标志
//        ready_to_send = 1;      // 设置发送准备标志
//    }
//}

//// 主函数
//void main() {
//    // 初始化串口
//    uart_init();
//    
//    // 上电发送"Hello!"（使用中断发送）
//    uart_send_string("Hello!");
//    
//    while(1) {
//        // 检查是否有新数据到达
//        if(new_data_received) 
//		{
//            new_data_received = 0; // 清除标志
//            
//            // 判断字符并回复
//            if(received_char == 'K') 
//			{
//                uart_send_string("YES\n\r");
//            } 
//			else 
//			{
//                uart_send_string("NO\n\r");
//            }
//        }
//    }
//}

