/*
程序名：第19集中示例程序KEIL工程与电路图\示例03-PCA实现RGB三色LED控制程序
编写人：杜洋
时间：21世纪第10坤年
说明：
单片机型号：STC15F2K60S2
内部时钟频繁：11.0592MHz
电路连接：一个LED接在单片机第1脚低电平点亮
效果：上电后LED闪烁
*/




#include "STC15F2K60S2.h" //调用单片机头文件

//以下数组表的颜色值只用于视频演示
//如果想得到好看的颜色，需要手工调整参数得出
unsigned char code RGBdata[]={ //三色组合数据表
//每组3个值对应RGB灯的占空比
	0xFF,0x00,0x00, //0【纯红】
	0xFF,0x10,0x00, //3
	0xFF,0x50,0x00, //6
	0xFF,0xA0,0x00, //9
	0xFF,0xFF,0x00, //12
	0xA0,0xFF,0x00,	//15
	0x50,0xFF,0x00, //18	
	0x10,0xFF,0x00, //21	
	0x00,0xFF,0x00, //24【纯绿】
	0x00,0xFF,0x10, //27	
	0x00,0xFF,0x50, //30	
	0x00,0xFF,0xA0, //33	
	0x00,0xFF,0xFF, //36	
	0x00,0xA0,0xFF, //39	
	0x00,0x50,0xFF, //42	
	0x00,0x10,0xFF, //45	
	0x00,0x00,0xFF, //48【纯蓝】
	0x10,0x00,0xFF, //51
	0x50,0x00,0xFF, //54	
	0xA0,0x00,0xFF, //57	
	0xFF,0x00,0xFF, //60	
	0xFF,0x00,0xA0, //63	
	0xFF,0x00,0x50, //66		
	0xFF,0x00,0x10, //69		
	0xFF,0xFF,0xFF, //72【白】				
	
};

void DELAY_MS (unsigned int a){ //1毫秒延时函数
    unsigned int i;
    while( a-- != 0){
        for(i = 0; i < 580; i++);
    }
}

void main ( ) //主函数
{
    unsigned int t; //定义占空比值存储变量	
		t=0;
		//LED灯IO接口模式和初始电平
		P1M0=0x03;//将三色LED连接的引脚全部设置为【推挽模式】M0为1
		P3M0=0x80;
		P1=0xFF;
		P3=0xFF;
	
		//初始化2个按键（默认双向模式）
		P00=1;//设置【按键+】的2个引脚的电平
		P02=0;//使按键另一引脚接GND	
	
		//以下是摘自STC官方PCA示例程序
		#define CCP_S0 0x10                 //P_SW1.4
		#define CCP_S1 0x20                 //P_SW1.5	

		//选择PWM输出端口复用在哪几个IO端口上（可按需求去掉//屏蔽）
		ACC = P_SW1;
		ACC &= ~(CCP_S0 | CCP_S1);      //CCP_S0=0 CCP_S1=0
    P_SW1 = ACC;                    //(P1.2/ECI, P1.1/CCP0, P1.0/CCP1, P3.7/CCP2)
    
//  ACC = P_SW1;
//  ACC &= ~(CCP_S0 | CCP_S1);      //CCP_S0=1 CCP_S1=0
//  ACC |= CCP_S0;                  //(P3.4/ECI_2, P3.5/CCP0_2, P3.6/CCP1_2, P3.7/CCP2_2)
//  P_SW1 = ACC;  
 
//  ACC = P_SW1;
//  ACC &= ~(CCP_S0 | CCP_S1);      //CCP_S0=0 CCP_S1=1
//  ACC |= CCP_S1;                  //(P2.4/ECI_3, P2.5/CCP0_3, P2.6/CCP1_3, P2.7/CCP2_3)
//  P_SW1 = ACC;  
	
	  //设置PCA功能寄存器
    CCON = 0; //初始化PCA控制寄存器//PCA定时器停止//清除CF标志//清除模块中断标志
    CL = 0;   //复位PCA寄存器
    CH = 0;
    CMOD = 0x02; //设置PCA时钟源//禁止PCA定时器溢出中断
				
		//设置PCA的PWM工作模式（选择8位模式）
    PCA_PWM0 = 0x00; //PCA模块0工作于8位PWM
    CCAP0H = CCAP0L = 0x00; 	//PWM0的占空比设置（范围0x00~0xFF）       
    CCAPM0 = 0x42; //PCA模块0为8位PWM模式
		
    PCA_PWM1 = 0x00;                //PCA模块1工作于8位PWM
    CCAP1H = CCAP1L = 0x00; //PWM1的占空比设置（范围0x00~0xFF）
    CCAPM1 = 0x42;                  //PCA模块1为8位PWM模式

    PCA_PWM2 = 0x00;                //PCA模块2工作于8位PWM
    CCAP2H = CCAP2L = 0x00; //PWM2的占空比设置（范围0x00~0xFF）
    CCAPM2 = 0x42;                  //PCA模块2为8位PWM模式		
	
    CR = 1; //PCA定时器开始工作	
		
		
    while(1) //主循环
    {
				//判断【按键+】
				if(P00 == 0){ //判断按键是否按下（按下为0）
					DELAY_MS(20); //延时躲开抖动
					if(P00 == 0){ //稳定后再次判断按键是否按下（按下为0）
						
						CCAP0H =CCAP0L = ~RGBdata[t]; //PWM0的占空比【红】
						CCAP1H =CCAP1L = ~RGBdata[t+1]; //PWM0的占空比【绿】
						CCAP2H =CCAP2L = ~RGBdata[t+2]; //PWM0的占空比【蓝】
						
						t+=3; //切换到下一组的3个颜色数据
						if(t>72)t=0; //当数据大于数组最大值时t清0
						
						while(P00 == 0);//等待按键放开
						DELAY_MS(20); //延时躲开抖动
					}			  
				} 
    }        
}