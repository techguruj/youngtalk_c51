/*
程序名：第10集中示例程序KEIL工程与电路图\示例03-点阵屏逐点扫描字母流动显示
编写人：杜洋
时间：21世纪第10坤年
说明：
单片机型号：STC15F2K60S2
内部时钟频繁：11.0592MHz
*/

#include "STC15F2K60S2.h" //调用单片机头文件

unsigned char DY_PWM; //每个点的显示延时时间（即用PWM占空比设置全屏亮度）

unsigned char code SPEED[]={//显示“SPEED”即速度设置字模数组
	0,0,0,0,0,0,0,0,//全屏空白
	0,0x26,0x49,0x49,0x49,0x32,0,0,//S
	0,0x7F,0x09,0x09,0x09,0x06,0,0,//P
	0,0x7F,0x49,0x49,0x49,0x41,0,0,//E
	0,0x7F,0x49,0x49,0x49,0x41,0,0,//E
	0,0x7F,0x41,0x41,0x41,0x3E,0,0,//D
	0,0,0,0,0,0,0,0,//全屏空白
};

#define	DY_LED1H	 	 P0  	//设置LED点阵屏连接的I/O口行组
#define	DY_LED1_H1	 P00  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H2	 P01  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H3	 P02  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H4	 P03  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H5	 P04  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H6	 P05  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H7	 P06  //设置LED点阵屏连接的I/O口
#define	DY_LED1_H8	 P07  //设置LED点阵屏连接的I/O口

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
				for(i = 0; i < 1; i++);//更短的延时时间，使64个灯扫描全亮时不闪烁
    } 				   
}
/*********************************************************************************************/
void dis_off (void){//关所有显示
	DY_LED1H = 0x00; //控制所有IO反向 点阵屏所有灯灭
	DY_LED1L = 0xff;
	delay(10-DY_PWM); //占空比延时（点亮时长是DY_PWM，熄灭时长是10-DY_PWM，一个点的总时长是10）
}
/*********************************************************************************************/
void displayHH1 (unsigned char d){ //第1列横向显示程序
	if(d & 0x01){DY_LED1_H1 = 1;DY_LED1_L1 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x02){DY_LED1_H2 = 1;DY_LED1_L1 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x04){DY_LED1_H3 = 1;DY_LED1_L1 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x08){DY_LED1_H4 = 1;DY_LED1_L1 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x10){DY_LED1_H5 = 1;DY_LED1_L1 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x20){DY_LED1_H6 = 1;DY_LED1_L1 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x40){DY_LED1_H7 = 1;DY_LED1_L1 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x80){DY_LED1_H8 = 1;DY_LED1_L1 = 0;}  delay(DY_PWM);  dis_off();
}                                                              
																														  
void displayHH2 (unsigned char d){ //第2列横向显示程序       
	if(d & 0x01){DY_LED1_H1 = 1;DY_LED1_L2 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x02){DY_LED1_H2 = 1;DY_LED1_L2 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x04){DY_LED1_H3 = 1;DY_LED1_L2 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x08){DY_LED1_H4 = 1;DY_LED1_L2 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x10){DY_LED1_H5 = 1;DY_LED1_L2 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x20){DY_LED1_H6 = 1;DY_LED1_L2 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x40){DY_LED1_H7 = 1;DY_LED1_L2 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x80){DY_LED1_H8 = 1;DY_LED1_L2 = 0;}  delay(DY_PWM);  dis_off();
}                                                              
																														  
void displayHH3 (unsigned char d){ //第3列横向显示程序       
	if(d & 0x01){DY_LED1_H1 = 1;DY_LED1_L3 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x02){DY_LED1_H2 = 1;DY_LED1_L3 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x04){DY_LED1_H3 = 1;DY_LED1_L3 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x08){DY_LED1_H4 = 1;DY_LED1_L3 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x10){DY_LED1_H5 = 1;DY_LED1_L3 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x20){DY_LED1_H6 = 1;DY_LED1_L3 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x40){DY_LED1_H7 = 1;DY_LED1_L3 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x80){DY_LED1_H8 = 1;DY_LED1_L3 = 0;}  delay(DY_PWM);  dis_off();
}                                                              
																														  
void displayHH4 (unsigned char d){ //第4列横向显示程序       
	if(d & 0x01){DY_LED1_H1 = 1;DY_LED1_L4 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x02){DY_LED1_H2 = 1;DY_LED1_L4 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x04){DY_LED1_H3 = 1;DY_LED1_L4 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x08){DY_LED1_H4 = 1;DY_LED1_L4 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x10){DY_LED1_H5 = 1;DY_LED1_L4 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x20){DY_LED1_H6 = 1;DY_LED1_L4 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x40){DY_LED1_H7 = 1;DY_LED1_L4 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x80){DY_LED1_H8 = 1;DY_LED1_L4 = 0;}  delay(DY_PWM);  dis_off();
} 

void displayHH5 (unsigned char d){ //第5列横向显示程序
	if(d & 0x01){DY_LED1_H1 = 1;DY_LED1_L5 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x02){DY_LED1_H2 = 1;DY_LED1_L5 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x04){DY_LED1_H3 = 1;DY_LED1_L5 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x08){DY_LED1_H4 = 1;DY_LED1_L5 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x10){DY_LED1_H5 = 1;DY_LED1_L5 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x20){DY_LED1_H6 = 1;DY_LED1_L5 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x40){DY_LED1_H7 = 1;DY_LED1_L5 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x80){DY_LED1_H8 = 1;DY_LED1_L5 = 0;}  delay(DY_PWM);  dis_off();
}                                                              
																														   
void displayHH6 (unsigned char d){ //第6列横向显示程序       
	if(d & 0x01){DY_LED1_H1 = 1;DY_LED1_L6 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x02){DY_LED1_H2 = 1;DY_LED1_L6 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x04){DY_LED1_H3 = 1;DY_LED1_L6 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x08){DY_LED1_H4 = 1;DY_LED1_L6 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x10){DY_LED1_H5 = 1;DY_LED1_L6 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x20){DY_LED1_H6 = 1;DY_LED1_L6 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x40){DY_LED1_H7 = 1;DY_LED1_L6 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x80){DY_LED1_H8 = 1;DY_LED1_L6 = 0;}  delay(DY_PWM);  dis_off();
}                                                              
																														   
void displayHH7 (unsigned char d){ //第7列横向显示程序       
	if(d & 0x01){DY_LED1_H1 = 1;DY_LED1_L7 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x02){DY_LED1_H2 = 1;DY_LED1_L7 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x04){DY_LED1_H3 = 1;DY_LED1_L7 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x08){DY_LED1_H4 = 1;DY_LED1_L7 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x10){DY_LED1_H5 = 1;DY_LED1_L7 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x20){DY_LED1_H6 = 1;DY_LED1_L7 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x40){DY_LED1_H7 = 1;DY_LED1_L7 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x80){DY_LED1_H8 = 1;DY_LED1_L7 = 0;}  delay(DY_PWM);  dis_off();
}                                                              
																														   
void displayHH8 (unsigned char d){ //第8列横向显示程序       
	if(d & 0x01){DY_LED1_H1 = 1;DY_LED1_L8 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x02){DY_LED1_H2 = 1;DY_LED1_L8 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x04){DY_LED1_H3 = 1;DY_LED1_L8 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x08){DY_LED1_H4 = 1;DY_LED1_L8 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x10){DY_LED1_H5 = 1;DY_LED1_L8 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x20){DY_LED1_H6 = 1;DY_LED1_L8 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x40){DY_LED1_H7 = 1;DY_LED1_L8 = 0;}  delay(DY_PWM);  dis_off();
	if(d & 0x80){DY_LED1_H8 = 1;DY_LED1_L8 = 0;}  delay(DY_PWM);  dis_off();
}
/*********************************************************************************************/
void diplay_data(unsigned char l,unsigned char d){//扫描到对应列时显示此列的SPEED[]数组内容
	if(l == 0)displayHH1(d); //将显示数据送入		
	if(l == 1)displayHH2(d); //将显示数据送入	
	if(l == 2)displayHH3(d); //将显示数据送入		
	if(l == 3)displayHH4(d); //将显示数据送入	
	if(l == 4)displayHH5(d); //将显示数据送入		
	if(l == 5)displayHH6(d); //将显示数据送入	
	if(l == 6)displayHH7(d); //将显示数据送入		
	if(l == 7)displayHH8(d); //将显示数据送入	
} 
/*********************************************************************************************/
void main (void){ //主程序 
	unsigned int a,b,c;//主函数中用的通用变量	
	P0M0 = 0xff; //设置I/O口工作方式（行列为推挽模式）
	P0M1 = 0x00;
	P1M0 = 0xff;
	P1M1 = 0x00;
	dis_off();//初始状态下关所有灯 
	DY_PWM = 9;//可调节点阵显示整体亮度值（1最暗，9最亮）	
	
	while (1){//主循环
		for(b=0;b<48;b++){//流动时列位移次数（b的最大值计算：b=(字数-1)*8)）
			for(c=0;c<50;c++){//每个字母的停留时长
	   			for(a=0;a<8;a++){//每个字母动态扫描8列（a的最大值不能修改）
					diplay_data(a,SPEED[b+a]);//扫描到对应列时显示此列的SPEED[]数组内容
				}
			}
		}
  }
}
/*********************************************************************************************/

