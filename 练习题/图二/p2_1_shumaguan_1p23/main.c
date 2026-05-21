//#include <REGX52.H>

//#define uchar unsigned char  // 定义 uchar 为 unsigned char 的简写
//#define DELAY -1000		 	 // 延时（us）

//sbit KEY = P3^2;

//// 共阴极数码管段码表，0~9，A~F，H，-（以编码顺序排列）
//uchar code seg_code[] = {
//    0x3F, // 0
//    0x06, // 1
//    0x5B, // 2
//    0x4F, // 3
//    0x66, // 4
//    0x6D, // 5
//    0x7D, // 6
//    0x07, // 7
//    0x7F, // 8
//    0x6F, // 9
//    0x73, // 10 = P  0111 0011
//    0x48, // 11 = '='0100    1000
//    0x76, // 12 = H（备用）
//    0x40, // 13 = '-'（备用）
//    0x00  // 14 = 空白
//};

//// 两组需要显示的数据（数组中元素是 seg_code 的索引）
//uchar display1[4] = {1, 10, 2, 3};  
//uchar display2[4] = {11, 1, 2, 3};   

//uchar current = 0;
//uchar disbuff[4];

//void Delay_ms(unsigned int ms)
//{
//	unsigned int i, j;
//	
//	for (i = 0; i < ms; i++)
//		for (j = 0; j < 123; j++);
//}

//void INT0_init()
//{
//	IT0 = 1;
//	EX0 = 1;
//}

//void Timer0_init()
//{
//	TMOD |= 0x01;
//	
//	TH0 = DELAY >> 8;
//	TL0 = DELAY;
//	
//	ET0 = 1;
//	TR0 = 1;
//}

//void update_display()
//{
//	uchar i;
//	
//	if (current == 0)
//	{
//		for(i = 0; i < 4; i++)
//			disbuff[i] = seg_code[display1[i]];
//	}
//	else
//	{
//		for(i = 0; i < 4; i++)
//			disbuff[i] = seg_code[display2[i]];
//	}
//}

//void INT0_ISR() interrupt 0
//{
//	Delay_ms(10);
//	if(KEY == 0)
//	{
//		current = !current;
//		update_display();
//	}
//}

//void Timer0_ISR() interrupt 1
//{
//	static uchar i;
//	
//	P0 = disbuff[i];
//	P1 |= 0xF0;
//	P1 &= ~(1 << (4+i));
//	
//	//!~!!!
//	if (++i >= 4)
//	{
//		i = 0;
//	}
//	
//	TH0 = DELAY >> 8;
//	TL0 = DELAY;
//}

//void main()
//{
//	Timer0_init();
//	INT0_init();
//	
//	EA = 1;
//	
//	update_display();
//	
//	while (1);
//}


#include <REGX52.H>  // 引入51单片机的寄存器定义头文件

#define uchar unsigned char  // 定义 uchar 为 unsigned char 的简写
#define DELAY -1000		 	 // 延时（us）

sbit KEY = P3^2;  // 将P3.2定义为按键输入引脚（外部中断0）

// 两组需要显示的数据（数组中元素是 seg_code 的索引）
uchar display1[4] = {1, 10, 2, 3};  
uchar display2[4] = {11, 1, 2, 3};   

uchar current_display = 0;        // 当前显示内容的标志（0或1）
uchar display_buff[4];            // 显示缓冲区，用于保存当前显示的段码

// 共阴极数码管段码表，0~9，A~F，H，-（以编码顺序排列）
uchar code seg_code[] = {
    0x3F, // 0
    0x06, // 1
    0x5B, // 2
    0x4F, // 3
    0x66, // 4
    0x6D, // 5
    0x7D, // 6
    0x07, // 7
    0x7F, // 8
    0x6F, // 9
    0x73, // 10 = P  0111 0011
    0x48, // 11 = '='0100    1000
    0x76, // 12 = H（备用）
    0x40, // 13 = '-'（备用）
    0x00  // 14 = 空白
};

// 延时函数：大约延时 ms 毫秒（不精确，仅用于消抖）
void Delay_ms(unsigned int ms)
{	
	unsigned int i, j;
	for (i = 0; i < ms; i++)
	{
		for (j = 0; j < 123; j++);  // 内部空转延时
	}
}

// 初始化中断：只启用外部中断0（INT0）
void init_interrupt()
{
	EX0 = 1;  // 使能外部中断0
	IT0 = 1;  // 设置 INT0 为边沿触发（下降沿）
}

// 更新显示缓冲区的段码数据
void update_display()
{
	uchar i;
	if (current_display == 0)  // 若当前显示为第一组数据
	{
		for (i = 0; i < 4; i++)
		{
			display_buff[i] = seg_code[display1[i]];  // 显示 display1 的段码
		}
	}
	else  // 否则显示第二组数据
	{
		for (i = 0; i < 4; i++)
		{	
			display_buff[i] = seg_code[display2[i]];
		}
	}
}

// 外部中断0服务函数：切换显示数据，并消抖
void external0_ISR(void) interrupt 0
{
	/*	
	Delay_ms(10);
	if(KEY == 0)
	{
		current = !current;
		update_display();
	}*/
	current_display = !current_display;  // 切换显示标志（0/1）
	update_display();                    // 更新缓冲区
	Delay_ms(10);                        // 延时消抖
}

// 定时器0中断服务函数：扫描显示每一位数码管
void timer0_ISR(void) interrupt 1
{		
	static uchar i = 0;      // 静态变量，用于记录当前位数（0~3）
	P0 = display_buff[i];    // 将当前位的段码送入P0口（连接段选）

	P1 |= 0xF0;              // P1.4~P1.7先全部置高（关闭位选）
	P1 &= ~(1 << (4 + i));   // 仅将当前位拉低，实现位选

	if (++i >= 4)            // 下一位（0~3循环）
	{	
		i = 0;
	}

	// 重载定时器初值，实现定时
	TH0 = DELAY >> 8; 		   		   // 设置定时初值（高8位）
	TL0 = DELAY; 			   // 设置定时初值（低8位）
}

// 主函数
void main()
{
	TMOD = 0x01;               // 设置定时器0为模式1（16位定时器）
	TH0 = DELAY >> 8; 		   // 设置定时初值（高8位）
	TL0 = DELAY; 	   // 设置定时初值（低8位）
	
	ET0 = 1;                   // 使能定时器0中断
	TR0 = 1;                   // 启动定时器0
	
	init_interrupt();          // 初始化外部中断
	EA = 1;                    // 全局中断使能
	
	update_display();          // 初始化显示缓冲区
	
	while(1);
}