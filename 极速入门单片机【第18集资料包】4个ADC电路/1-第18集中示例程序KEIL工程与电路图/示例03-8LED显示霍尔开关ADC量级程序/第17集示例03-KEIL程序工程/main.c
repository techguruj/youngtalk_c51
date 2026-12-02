/*
程序名：第18集中示例程序KEIL工程与电路图\示例03-8LED显示霍尔开关ADC量级程序
编写人：杜洋
时间：21世纪第10坤年
说明：
单片机型号：STC15F2K60S2
内部时钟频繁：11.0592MHz
*/

#include "STC15F2K60S2.h" //调用单片机头文件

unsigned int	BUF; //用于存储ADC数值的全局变量

#define	LED1	 P25  //设置LED连接的I/O口
#define	LED2	 P23  //设置LED连接的I/O口
#define	LED3	 P21  //设置LED连接的I/O口
#define	LED4	 P44  //设置LED连接的I/O口
#define	LED5	 P41  //设置LED连接的I/O口
#define	LED6	 P36  //设置LED连接的I/O口
#define	LED7	 P34  //设置LED连接的I/O口
#define	LED8	 P32  //设置LED连接的I/O口           

/**********************************************************************************************/
void ADC_INT(void) interrupt 5 //ADC中断处理函数（ADC中断序号【5】）
{
		BUF = ADC_RES; //只将10位中的高8位放入变量
		ADC_CONTR = 0x88+5; //将【电源/速度/标志位/开启+端口号】写入ADC寄存器
}
/*********************************************************************************************/
void main()
{
	//LED灯IO接口模式和初始电平
	P2M0=0x7F;//将LED连接的引脚全部设置为【推挽模式】M0为1
	P3M0=0xFC;
	P4M0=0x16;
	P2=0xFF;
	P3=0xFF;
	P4=0xFF;

	//ADC功能和电位器接口部分	
	P1M0 = 0xFF; //设置P1组全部为推挽模式
	P1M1 = 0x00;
	P15 = 1; //设置连接电位器的IO端口（P1.5是ADC输入端）
	P16 = 0; //设置连接电位器的IO端口（P1.6为低电平，代替GND）
	P17 = 1; //设置连接电位器的IO端口（P1.7为高电平，代替VCC）
	
	P1ASF = 0x01<<5; //ADC输入接口改为【P1.5】
	ADC_CONTR = 0x88+5; //将【电源/速度/标志位/开启+端口号】写入ADC寄存器
	EADC = 1; //开启ADC中断允许
	EA   = 1; //开启总中断开关

	while(1)
    {
				//无磁极时数值在128左右，N极和S极时LED将分别增加或减少
				if(BUF>=48)		LED1=0; else LED1=1;//按ADC数值点亮每个灯
				if(BUF>=68)		LED2=0; else LED2=1;//LED=0点亮，LED=1时熄灭
				if(BUF>=88)		LED3=0; else LED3=1;
				if(BUF>=108)	LED4=0; else LED4=1;
				if(BUF>=128)	LED5=0; else LED5=1;
				if(BUF>=148)	LED6=0; else LED6=1;
				if(BUF>=168)	LED7=0; else LED7=1;
				if(BUF>=188)	LED8=0; else LED8=1;		
    }
}

