#include <REG52.H>
#include <ABSACC.H>

#define uint unsigned int

void Delay(uint ms) {
    uint i,j;
    for(i=0;i<ms;i++)
        for(j=0;j<123;j++);
}

//fuxi
void main()
{
	uint i;
	while(1)
	{
		for (i = 0; i <= 102; i++)
		{
			XBYTE[0xA000] = i;
			Delay(1);
		}
		for (i = 102; i > 0; i--)	// 不能取i >= 0 i-- = 256了
		{
			XBYTE[0xA000] = i;
			Delay(1);
		}
	}
}

//void main() {
//    uint i;
//    while(1) {
//        for(i=0; i<=179; i++) {
//            XBYTE[0xA000] = i; // 输出电压（Vout=5/256×i）首先计算出 3.5V 电压所对应的数字量3.5V ＝ Data ／ 256 ＊ 5 :Data ＝ 179
//            Delay(1);
//        }
//        for(i=179; i>0; i--) {
//            XBYTE[0xA000] = i;
//            Delay(1);
//        }
//    }
//}


//void main ()
//{
//	uint i = 0;
//	static char dir = 0;  // 初始设为向上递增
//	while (1)
//	{
//		if (dir == 0)
//		{
//			XBYTE[0xA000] = i++;
//			Delay(1);
//			if (i >= 179)
//			{
//				dir = 1; // 到达最大值，反向
//			}
//		}
//		else  // ← 这部分必须和上面 if 平级
//		{
//			XBYTE[0xA000] = i--;
//			Delay(1);
//			if (i <= 0)
//			{
//				dir = 0; // 到达最小值，再次反向
//			}
//		}
//	}
//}


//if(direction == 0) {
//      value++;
//      if(value >= 102) direction = 1; // 到达最大值
//    } else {
//      value--;
//      if(value <= 0) direction = 0; // 到达最小值
//    }
//"2V = (数字量 / 255) × 5V
//数字量 = (2 / 5) × 255 ≈ 102"