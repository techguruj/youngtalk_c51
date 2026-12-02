/*
程序名：第12集中示例程序KEIL工程与电路图\示例01-INT0外部中断按键控制LED开关
编写人：杜洋
时间：21世纪第10坤年
说明：
单片机型号：STC15F2K60S2
内部时钟频繁：11.0592MHz
*/


#include "STC15F2K60S2.h" //调用单片机头文件

#define	LED1	 P00  //设置LED连接的I/O口
#define	LED2	 P01  //设置LED连接的I/O口
#define	KEY1	 P32  //设置按键连接的I/O口

void DELAY_MS (unsigned int a){ //1毫秒延时函数
    unsigned int i;
    while( a-- != 0){
        for(i = 0; i < 580; i++);//1毫秒循环次数580
    }
}

void INT0_DELAY_MS (unsigned int a){ //1毫秒延时函数【INT0专用】
    unsigned int i;
    while( a-- != 0){
        for(i = 0; i < 580; i++);//1毫秒循环次数580
    }
}

void INT0_KEY(void) interrupt 0  //INT0中断入口【序号是0】
{  
		EA = 0; //总中断开关【进入处理程序后关，防止其他中断干扰】
		if(KEY1 == 0){ //判断按键是否按下（按下为0）
				INT0_DELAY_MS(20); //延时躲开抖动
				if(KEY1 == 0){ //稳定后再次判断按键是否按下（按下为0）
					LED2 = ~ LED2; //将输出控制端口状态反转
				}			
		} 
		EA = 1; //总中断允许开关		
}


void main (void)//主函数
{
    //LED灯的IO端口设置
		P0M0 = 0x03;  //IO端口模式设置【P00和P01推挽】
		P0M1 = 0x00;  //IO端口模式设置
		LED1  = 0; //输出端口的初始状态
		LED2  = 0; //输出端口的初始状态
	
		//中断功能初始化（INT0端口复用P32）
		KEY1 = 1; //端口的初始状态【双向模式的高电平】
		IT0 = 1; //设置INT0中断类型 (1下降沿，0上升/下降沿)
		PX0 = 0; //如没有特别重要的中断，可不设置PX
    EX0 = 1; //INT0外部中断开关
    EA = 1; //总中断开关

	
		while(1) //主循环
    {
        LED1 = 1;  //控制LED状态（推挽模式下1为点亮，0为熄灭）
        DELAY_MS(500); //延时参数中的时间（单位毫秒）
        LED1 = 0;  //控制LED状态（推挽模式下1为点亮，0为熄灭）
        DELAY_MS(500); //延时参数中的时间（单位毫秒）
    }        
}

