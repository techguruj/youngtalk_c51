/*********************************************************************************************
文件说明：
	本文件包含关于EEPROM的驱动程序。
	调用EEPROM_WRITE()函数直接把EEPROM_BUF写入0x000地址开始的空间。
	调用EEPROM_READ()函数直接把0x000地址开始处的值读到EEPROM_BUF。
	注意这里面有 _nop_() 函数，要用到 intrins.h 头文件
/*********************************************************************************************/
#include "intrins.h"

typedef unsigned char  INT8U;
typedef unsigned int   INT16U;
unsigned char  EEPROM_BUF[2]={0};//EEPROM保存的数组【全局变量】可在main.c中调用
//可以根据实际需要的字节数量修改EEPROM_BUF数组数量

union union_temp16 //用于临时数据转换的结构体定义
{
    INT16U un_temp16;
    INT8U  un_temp8[2];
} my_unTemp16;
/*********************************************************************************************/
#define WD1	0x5A	//EEPROM必须设置数据【禁止修改】
#define WD2	0xA5  //EEPROM必须设置数据【禁止修改】
//
//【请选择】以下是可选择的EEPROM时钟设置，要根据实际时钟值选择
//#define ENABLE_ISP 0x84	//系统工作时钟<6MHz 时，对IAP_CONTR 寄存器设置此值
#define ENABLE_ISP 0x83	 //系统工作时钟<12MHz 时，对IAP_CONTR 寄存器设置此值
//#define ENABLE_ISP 0x82	//系统工作时钟<20MHz 时，对IAP_CONTR 寄存器设置此值
//#define ENABLE_ISP 0x81	//系统工作时钟<24MHz 时，对IAP_CONTR 寄存器设置此值
//#define ENABLE_ISP 0x80	//系统工作时钟<30MHz 时，对IAP_CONTR 寄存器设置此值
/*********************************【以下是底层函数】*******************************************/
void IAP_Disable(){ //关闭IAP功能
    IAP_CONTR = 0;      //关闭IAP 功能
    IAP_CMD   = 0;      //清命令寄存器,使命令寄存器无命令,此句可不用
    IAP_TRIG  = 0;      //清命令触发寄存器,使命令触发寄存器无触发,此句可不用
    IAP_ADDRH = 0;
    IAP_ADDRL = 0;
}
/*********************************************************************************************/
//单字节读取（参数：地址）（返回值：读出的1个字节数据）
INT8U Byte_Read (INT16U add){
    IAP_DATA = 0x00;
    IAP_CMD = 0x01;                 //IAP/ISP/EEPROM 字节读命令
    my_unTemp16.un_temp16 = add;
    IAP_ADDRH = my_unTemp16.un_temp8[0];    //设置目标单元地址的高8 位地址
    IAP_ADDRL = my_unTemp16.un_temp8[1];    //设置目标单元地址的低8 位地址
    IAP_TRIG = WD1;   //先送 WD1,再送WD2 到ISP/IAP 触发寄存器,每次都需如此
    IAP_TRIG = WD2;   //送完WD2 后，ISP/IAP 命令立即被触发起动
    _nop_();
    return (IAP_DATA);
}
/*********************************************************************************************/
//单字节写入（参数：地址,数据）
void Byte_Program(INT16U add, INT8U ch){
    IAP_CMD = 0x02;                 //IAP/ISP/EEPROM 字节编程命令
    my_unTemp16.un_temp16 = add;
    IAP_ADDRH = my_unTemp16.un_temp8[0];    //设置目标单元地址的高8 位地址
    IAP_ADDRL = my_unTemp16.un_temp8[1];    //设置目标单元地址的低8 位地址
    IAP_DATA = ch;    //要编程的数据先送进IAP_DATA 寄存器
    IAP_TRIG = WD1;   //先送 WD1,再送WD2 到ISP/IAP 触发寄存器,每次都需如此
    IAP_TRIG = WD2;   //送完WD2 后，ISP/IAP 命令立即被触发起动
    _nop_();
}
/*********************************************************************************************/
//擦除扇区, 入口:DPTR = 扇区地址（参数是0x000~0x1FF为扇区1，0x200~0x3FF为扇区2）
void Sector_Erase(INT16U add){
    //ISP_CONTR = ENABLE_ISP;         //打开IAP功能, 设置Flash 操作等待时间
    IAP_CMD = 0x03;                 //IAP/ISP/EEPROM扇区擦除命令
    my_unTemp16.un_temp16 = add;
    IAP_ADDRH = my_unTemp16.un_temp8[0];    //设置目标单元地址的高8 位地址
    IAP_ADDRL = my_unTemp16.un_temp8[1];    //设置目标单元地址的低8 位地址
    IAP_TRIG = WD1;   //先送 WD1,再送WD2 到ISP/IAP 触发寄存器,每次都需如此
    IAP_TRIG = WD2;   //送完WD2 后，ISP/IAP 命令立即被触发起动
    _nop_();
}
/*********************************【以上是底层函数】*******************************************/

/******************************【以下是应用层函数】**************************************/
//向EEPROM的地址0开始写入a个字节数据（参数是数据数量）
void EEPROM_WRITE (unsigned char a){
	unsigned char i;
	IAP_CONTR = ENABLE_ISP;//打开IAP功能, 设置Flash操作等待时间	   
	Sector_Erase(0x000);//擦除扇区（参数是0x000~0x1FF为扇区1，0x200~0x3FF为扇区2）
	for(i=0;i<a;i++){
		Byte_Program(i,EEPROM_BUF[i]);//写入菜单和地址到EEPROM
	}		
	IAP_Disable();//关闭IAP功能, 清相关的特殊功能寄存器,使CPU 处于安全状态,
}

/***************************************************************************************/
//从EEPROM的地址0处读取a个字节到EEPROM_BUF数组（参数是数据数量）
void EEPROM_READ(unsigned char a){
	unsigned char i;
	IAP_CONTR = ENABLE_ISP;//打开IAP功能, 设置Flash操作等待时间
	for(i=0;i<a;i++){
		EEPROM_BUF[i] = Byte_Read(i);
	}
	IAP_Disable();//关闭IAP功能, 清相关的特殊功能寄存器,使CPU 处于安全状态,	
}
/**********************************************************************************************/
