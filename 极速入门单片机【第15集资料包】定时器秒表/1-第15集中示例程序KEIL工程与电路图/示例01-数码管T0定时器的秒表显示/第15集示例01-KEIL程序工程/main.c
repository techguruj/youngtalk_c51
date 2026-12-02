/*
程序名：第15集中示例程序KEIL工程与电路图\示例01-数码管T0定时器的秒表显示
编写人：杜洋
时间：21世纪第10坤年
说明：
单片机型号：STC15F2K60S2
内部时钟频繁：11.0592MHz
*/

#include "STC15F2K60S2.h" //调用单片机头文件

unsigned int COU; //进入T0中断的次数计数
unsigned int SS; //秒钟的存储
unsigned int MM; //分钟的存储

unsigned char DY_PWM; //每个点的显示延时时间（即用PWM占空比设置全屏亮度）

//数码管7段编码0到9数字的数组
unsigned char code disdata[]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};

#define	DY_LED1H	 	 P0  	//设置LED点阵屏连接的I/O口行组
#define	DY_LED1_H1	 P00  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H2	 P01  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H3	 P02  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H4	 P03  //设置LED点阵屏连接的I/O口

#define	DY_LED1L	 	 P1  	//设置LED点阵屏连接的I/O口列组												 
#define	DY_LED1_L1	 P10  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L2	 P11  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L3	 P12  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L4	 P13  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L5	 P14  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L6	 P15  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L7	 P16  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L8	 P17  //设置LED点阵屏连接的I/O口
/*********************************************************************************************/
void delay (unsigned int a){ //点阵屏全亮延时函数
    unsigned int i;
    while( a-- != 0){
				for(i = 0; i < 1; i++);//更短的延时时间，使灯扫描全亮时不闪烁
    } 				   
}
/*********************************************************************************************/
void dis_off (void){//关所有显示
	DY_LED1H = 0x00; //控制所有I/O反向 点阵屏所有灯灭
	DY_LED1L = 0xff;
	delay(10-DY_PWM); //控制亮度的PWM占空比延时
}
/*********************************************************************************************/
void displayHH1 (unsigned char d){ //第1列横向显示程序
	if(d & 0x01){DY_LED1_H1 = 1;DY_LED1_L1 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x02){DY_LED1_H1 = 1;DY_LED1_L2 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x04){DY_LED1_H1 = 1;DY_LED1_L3 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x08){DY_LED1_H1 = 1;DY_LED1_L4 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x10){DY_LED1_H1 = 1;DY_LED1_L5 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x20){DY_LED1_H1 = 1;DY_LED1_L6 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x40){DY_LED1_H1 = 1;DY_LED1_L7 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x80){DY_LED1_H1 = 1;DY_LED1_L8 = 0;}  delay(DY_PWM);  dis_off();
}                                                               
																															  
void displayHH2 (unsigned char d){ //第2列横向显示程序          
	if(d & 0x01){DY_LED1_H2 = 1;DY_LED1_L1 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x02){DY_LED1_H2 = 1;DY_LED1_L2 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x04){DY_LED1_H2 = 1;DY_LED1_L3 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x08){DY_LED1_H2 = 1;DY_LED1_L4 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x10){DY_LED1_H2 = 1;DY_LED1_L5 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x20){DY_LED1_H2 = 1;DY_LED1_L6 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x40){DY_LED1_H2 = 1;DY_LED1_L7 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x80){DY_LED1_H2 = 1;DY_LED1_L8 = 0;}  delay(DY_PWM);  dis_off();
}                                                               
																															  
void displayHH3 (unsigned char d){ //第3列横向显示程序          
	if(d & 0x01){DY_LED1_H3 = 1;DY_LED1_L1 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x02){DY_LED1_H3 = 1;DY_LED1_L2 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x04){DY_LED1_H3 = 1;DY_LED1_L3 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x08){DY_LED1_H3 = 1;DY_LED1_L4 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x10){DY_LED1_H3 = 1;DY_LED1_L5 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x20){DY_LED1_H3 = 1;DY_LED1_L6 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x40){DY_LED1_H3 = 1;DY_LED1_L7 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x80){DY_LED1_H3 = 1;DY_LED1_L8 = 0;}  delay(DY_PWM);  dis_off();
}                                                               
																															  
void displayHH4 (unsigned char d){ //第4列横向显示程序          
	if(d & 0x01){DY_LED1_H4 = 1;DY_LED1_L1 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x02){DY_LED1_H4 = 1;DY_LED1_L2 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x04){DY_LED1_H4 = 1;DY_LED1_L3 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x08){DY_LED1_H4 = 1;DY_LED1_L4 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x10){DY_LED1_H4 = 1;DY_LED1_L5 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x20){DY_LED1_H4 = 1;DY_LED1_L6 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x40){DY_LED1_H4 = 1;DY_LED1_L7 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x80){DY_LED1_H4 = 1;DY_LED1_L8 = 0;}  delay(DY_PWM);  dis_off();
} 
/*********************************************************************************************/
//T0定时器中断处理函数
void T0_INT(void) interrupt 1  //T0定时器中断入口【序号是1】
{  
	COU++; //进入T0中断的次数加1
	if(COU>99){ //当COU次数得到1秒后
		COU=0; //计数清0
		SS++;  //同时秒钟值加1
		if(SS>59){ //当秒钟大于59后
			SS=0;  //秒钟清0
			MM++; //分钟值加1
			if(MM>59)MM=0; //当分钟大于59后清0
		}
	}
}
/*********************************************************************************************/
//定时器T0初始化函数（在STC-ISP软件中的【定时器计算机】自动生成以下内容）
void Timer0_Init(void)		//10毫秒@11.0592MHz
{
	AUXR &= 0x7F;			//定时器时钟12T模式
	TMOD &= 0xF0;			//设置定时器模式
	TL0 = 0x00;				//设置定时初始值
	TH0 = 0xDC;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
}
/*********************************************************************************************/
void main (void){ //主程序 
	unsigned int a;//主函数中用的通用变量	
	P0M0 = 0xff; //设置I/O口工作方式（行列为推挽模式）
	P0M1 = 0x00;
	P1M0 = 0xff;
	P1M1 = 0x00;
	a = 0; //a是计数值变量
	dis_off();//初始状态下关所有灯 
	DY_PWM = 9;//可调节点阵显示整体亮度值（1最暗，9最亮）	
	
	//以下是T0定时器初始化设置  
	COU = 0;//进入T0中断计数清0
	SS = 0;//秒钟值清0
	MM = 0;//分钟值清0
	
	Timer0_Init(); //初始值定时器参数（由STC-ISP自动生成）
	
	ET0 = 1;       //定时器T0中断（1开启，0关闭）
	EA  = 1; 			 //总中断开关（1开启，0关闭）

	while (1){//主循环
			displayHH1(disdata[MM%100/10]);//左起第1位的显示
			displayHH2(disdata[MM%10]+0x80);//左起第2位的显示（加0x80可显示冒号）
			displayHH3(disdata[SS%100/10]);//左起第3位的显示
			displayHH4(disdata[SS%10]);//左起第4位的显示
  }
}
/*********************************************************************************************/

