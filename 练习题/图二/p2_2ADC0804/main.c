#include <reg51.h>
#include <absacc.h> 

#define ADC_ADDR 0xB000    // ADC0804芯片地址
sbit LED = P1^0;           // LED指示灯连接P1.0 		(实际换一个不然会跳的)
sbit INT0_PIN = P3^2;      // INT0连接到ADC的INTR引脚

volatile bit adc_ready = 0; // 转换完成标志
unsigned char adc_value;    // ADC转换值

// 初始化函数
void init() 
{
    // 初始化外部中断0
    IT0 = 1;      // 设置INT0为下降沿触发
    EX0 = 1;      // 允许INT0中断
    EA = 1;       // 开启总中断
}

// 启动ADC转换
void start_adc_conversion() 
{
    XBYTE[ADC_ADDR] = 0xFF; // 启动AD转换（写入任意值）
}

// 读取ADC值
unsigned char read_adc_value() 
{
    while(INT0_PIN == 1); // 等待INT0下降沿（转换完成）
    return XBYTE[ADC_ADDR]; // 读取ADC值
}

// 主处理函数
void process_adc() 
{
    adc_ready = 0;
    adc_value = read_adc_value(); // 读取ADC值
    
//    P1 = adc_value; // 将转换值送至P1口
    
    // 判断电压（5V参考电压，1.5V对应77）
    if(adc_value > 77) 
	{
        LED = 0; // 高于1.5V，点亮LED
    } 
	else 
	{
        LED = 1; // 低于1.5V，熄灭LED
    }
}

// 外部中断0服务程序
void int0_isr() interrupt 0 
{
    adc_ready = 1; // 设置转换完成标志
}

// 主函数
void main() 
{
    init();
    start_adc_conversion(); // 启动第一次转换
    
    while(1) 
	{
        if(adc_ready) 
		{
            process_adc();         // 处理本次转换结果
            start_adc_conversion(); // 启动下一次转换
        }
    }
}


/*#include <REGX52.H>
#include <absacc.h> 

#define ADC_ADDR 0xB000
sbit LED = P1^0;

volatile bit adc_ready = 0;
unsigned char value;

void INT0_init()
{
	IT0 = 1;
	EX0 = 1;
	EA = 1;
}

void INT0_ISR()	interrupt 0
{
	adc_ready = 1;
}

void start_adc_conversion()
{
	XBYTE[ADC_ADDR] = 0xFF;
}

unsigned char read_adc_value()
{
	while(INT0 == 1);
	return XBYTE[ADC_ADDR];
}

void process_adc()
{
	value = read_adc_value();
	
	if (value > 77)
	{
		LED = 0;
	}
	else
	{
		LED = 1;
	}
}

void main()
{
	INT0_init();
	start_adc_conversion();
	
	while(1)
	{
		if (adc_ready == 1)
		{
			process_adc();
			start_adc_conversion();
		}
	}
}
*/
/*******************无外部中断 纯纯延时也能成*******************/

//#include <reg51.h>
//#include <absacc.h> // 提供XBYTE宏定义

//#define ADC_ADDR 0xB000 // ADC0804芯片地址
//sbit LED = P1^0;        // LED指示灯连接P1.0

//void delay_ms(unsigned int ms) {
//    unsigned int i, j;
//    for(i = 0; i < ms; i++)
//        for(j = 0; j < 120; j++);
//}

//void main() {
//    unsigned char adc_value;
//    
//    while(1) {
//        // 启动转换(写入任意值)
//        XBYTE[ADC_ADDR] = 0xFF;
//        
//        // 等待转换完成(约100μs)
//        delay_ms(1);
//        
//        // 读取转换结果
//        adc_value = XBYTE[ADC_ADDR];
//        
//        // 送P1口显示
//        P1 = adc_value;
//        
//        // 判断电压是否高于1.5V
//        // 参考电压Vref=5V时，1.5V对应数字量76.8 (≈77)
//        if(adc_value > 77) {
//            LED = 0; // 低电平点亮LED
//        } else {
//            LED = 1; // 高电平熄灭LED
//        }
//        
//        // 适当延时后进行下一次转换
//        delay_ms(100);
//    }
//}
