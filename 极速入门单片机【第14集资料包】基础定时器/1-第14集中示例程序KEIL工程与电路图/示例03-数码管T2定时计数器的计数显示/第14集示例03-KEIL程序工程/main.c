/*
程序名：第14集中示例程序KEIL工程与电路图\示例03-数码管T2定时计数器的计数显示
编写人：杜洋
时间：21世纪第10坤年
说明：
单片机型号：STC15F2K60S2
内部时钟频繁：11.0592MHz
*/

#include "STC15F2K60S2.h" //调用单片机头文件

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
void main (void){ //主程序 
	unsigned int a;//主函数中用的通用变量	
	P0M0 = 0xff; //设置I/O口工作方式（行列为推挽模式）
	P0M1 = 0x00;
	P1M0 = 0xff;
	P1M1 = 0x00;
	a = 0; //a是计数值变量
	dis_off();//初始状态下关所有灯 
	DY_PWM = 9;//可调节点阵显示整体亮度值（1最暗，9最亮）	
	
	//以下是T0定时计数器初始化设置
	P3M0 = 0x00;//将T2复用的P3.1接口设置为高阻（浮空）模式
	P3M1 = 0x02;  
	
	AUXR |= 0x08;  //设置T2计数（用或等于让b3位C/T为1）。
	TL2 = a;       //初始化计数值，将a的低8位（b7~b0）放入TL2
	TH2 = a >> 8;  //初始化计数值，将a的高8位（b15~b8）放入TH2
	AUXR |= 0x10; 	//定时计数器T2开启（用或等于让b4位T2R为1）

	while (1){//主循环
			a=(TH2<<8)+TL2;//将T1计数存储值放入a
			if(a>1000){ //当判断a的值大于1000
				AUXR &= 0xEF; //关闭T2（必须关闭后才能修改TH2和TL2）
				a=0; //让a的值归0
				TL2 = a;      //将a的低8位（b7~b0）放入TL2
				TH2 = a >> 8; //将a的高8位（b15~b8）放入TH2			
				AUXR |= 0x10; //T2开启				
			}
			displayHH1(disdata[a%10000/1000]);//左起第1位的显示
			displayHH2(disdata[a%1000/100]+0x80);//左起第2位的显示（加0x80可显示冒号）
			displayHH3(disdata[a%100/10]);//左起第3位的显示
			displayHH4(disdata[a%10]);//左起第4位的显示
  }
}
/*********************************************************************************************/

