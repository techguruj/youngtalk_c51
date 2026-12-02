/*
程序名：第19集中示例程序KEIL工程与电路图\示例02-PCA实现LED呼吸灯程序
编写人：杜洋
时间：21世纪第10坤年
说明：
单片机型号：STC15F2K60S2
内部时钟频繁：11.0592MHz
电路连接：一个LED接在单片机第1脚低电平点亮
效果：上电后LED闪烁
*/




#include "STC15F2K60S2.h" //调用单片机头文件

#define DY_SPEED	5 //设置每一个明亮级的停留时间（范围0~65535）
#define DY_PWM		0x100 //设置明亮的总级数（设置PCA为8位PWM时是0x100，不可更改）

void DELAY_MS (unsigned int a){ //1毫秒延时函数
    unsigned int i;
    while( a-- != 0){
        for(i = 0; i < 580; i++);
        //每1MHz的i上限值是52.4，乘以时钟频率的结果取整数。注意：此为粗略延时，精准延时请用定时器
        //例如：在STC-ISP中选择内部IRC时钟频率是11.0592MHz，52.4×11.0592=579.5，四舍五入=580
        //常用经典值：11.0592MHz=580，6MHz=314，12MHz=629，24MHz=1258，27MHz=1415）
    }
}


void main ( ) //主函数
{
    unsigned int t=1; //定义占空比值存储变量
		bit LOOP=0; //定义LOOP循环切换标志（切换渐亮和渐暗循环）	
	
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
    CCAP0H = CCAP0L =0x20; //PWM0的占空比为87.5% ((100H-20H)/100H)       
    CCAPM0 = 0x42; //PCA模块0为8位PWM模式
	
    CR = 1; //PCA定时器开始工作	
	
    while(1) //主循环
    {
				//LED变亮循环（负责占空比不断变大的循环）
				if(LOOP == 0){ //判断LOOP标志位 					
						CCAP0H =CCAP0L = t; //PWM0的占空比
						t++;//占空比值不断加1
						if(t>(DY_PWM-2))LOOP = 1; //当占空比到达最小值时，切换LOOP到变暗循环
						
						//下方延时函数并不参与生成PWM脉冲的工作，只是用来演示呼吸灯效果
						//可以用其他方式（如按键调节PWM）代替延时函数
						DELAY_MS(DY_SPEED); //延时等待（用于控制呼吸速度）
				}
				
				//LED变暗循环（负责占空比不断变小的循环）
				if(LOOP == 1){ //判断LOOP标志位 					
						CCAP0H =CCAP0L = t; //PWM0的占空比			
						t--;//占空比值不断减1
						if(t<2)LOOP = 0; //当占空比到达最大值时，切换LOOP到变亮循环
						
						//下方延时函数并不参与生成PWM脉冲的工作，只是用来演示呼吸灯效果
						//可以用其他方式（如按键调节PWM）代替延时函数
						DELAY_MS(DY_SPEED); //延时等待（用于控制呼吸速度）
				}
    }        
}