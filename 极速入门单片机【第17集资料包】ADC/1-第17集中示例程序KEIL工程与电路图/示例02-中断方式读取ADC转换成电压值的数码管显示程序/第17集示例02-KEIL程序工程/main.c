/*
程序名：第17集中示例程序KEIL工程与电路图\示例02-中断方式读取ADC转换成电压值的数码管显示程序
编写人：杜洋
时间：21世纪第10坤年
说明：
单片机型号：STC15F2K60S2
内部时钟频繁：11.0592MHz
*/

#include "STC15F2K60S2.h" //调用单片机头文件

unsigned char DY_PWM; //每个点的显示延时时间（即用PWM占空比设置全屏亮度）

unsigned int BUF; //用于存储ADC数值的全局变量

//数码管7段编码0到9数字的数组
unsigned char code disdata[]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};

#define	DY_LED1H	 	 P0  	//设置LED点阵屏连接的I/O口行组
#define	DY_LED1_H1	 P00  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H2	 P01  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H3	 P02  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H4	 P03  //设置LED点阵屏连接的I/O口

#define	DY_LED1L	 	 P2  	//设置LED点阵屏连接的I/O口列组												 
#define	DY_LED1_L1	 P20  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L2	 P21  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L3	 P22  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L4	 P23  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L5	 P24  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L6	 P25  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L7	 P26  //设置LED点阵屏连接的I/O口
#define	DY_LED1_L8	 P27  //设置LED点阵屏连接的I/O口

/*********************************************************************************************/
void DELAY_MS (unsigned int a){ //1毫秒延时函数
    unsigned int i; 
    while( a-- != 0){
        for(i = 0; i < 580; i++);
        //每1MHz的i上限值是52.4，乘以时钟频率的结果取整数。注意：此为粗略延时，精准延时请用定时器
        //例如：在STC-ISP中选择内部IRC时钟频率是11.0592MHz，52.4×11.0592=579.5，四舍五入=580
        //常用经典值：11.0592MHz=580，6MHz=314，12MHz=629，24MHz=1258，27MHz=1415）
    }
}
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

/**********************************************************************************************/
void ADC_INT(void) interrupt 5 //ADC中断处理函数（ADC中断序号【5】）
{
		unsigned long i; //定义长整型变量（32位）才能用于电压值转换的大数值计算 		
		i = (ADC_RES<<2)+ADC_RESL; //将ADC结果数值合并给a（用于数码管显示）
		BUF = (5000 * i)/1023; //ADC数值转换成电压值（5000表示参考电压是5000mV） 
		ADC_CONTR = 0x88+6; //将【电源/速度/标志位/开启+端口号】写入ADC寄存器
		//0x88+6表示：总电源=开启/速度=00（最慢）/标志位=0/转换=开启/端口号=6
}
/*********************************************************************************************/
void main (void){ //主程序 
	P0M0 = 0xff; //设置I/O口工作方式（行列为推挽模式）
	P0M1 = 0x00;
	P2M0 = 0xff;
	P2M1 = 0x00;
	dis_off();//初始状态下关所有灯 
	DY_PWM = 9;//可调节点阵显示整体亮度值（1最暗，9最亮）	
	
	P1M0 = 0xFF; //设置P1组全部为推挽模式
	P1M1 = 0x00;
	P15 = 1; //设置连接电位器的IO端口（P1.5为高电平，代替VCC）
	P16 = 1; //设置连接电位器的IO端口（P1.6是ADC输入端）
	P17 = 0; //设置连接电位器的IO端口（P1.7为低电平，代替GND）
	
	P1ASF = 0x01<<6;    //用参数CHA设置P1组端口哪个为模拟输入模式
	ADC_CONTR = 0x88+6; //将【电源/速度/标志位/开启+端口号】写入ADC寄存器
	EADC = 1; //开启ADC中断允许
	EA   = 1; //开启总中断开关


	while (1){//主循环
			displayHH1(disdata[BUF%10000/1000]);//左起第1位的显示
			displayHH2(disdata[BUF%1000/100]);//左起第2位的显示
			displayHH3(disdata[BUF%100/10]);//左起第3位的显示
			displayHH4(disdata[BUF%10]);//左起第4位的显示
  }
}
/*********************************************************************************************/

