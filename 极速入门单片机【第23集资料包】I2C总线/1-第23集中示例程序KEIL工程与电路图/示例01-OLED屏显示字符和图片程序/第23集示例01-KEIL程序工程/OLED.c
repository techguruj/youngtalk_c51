/********************************************************************
//【原创代码】洋桃电子 www.doyoung.net
//OLED 0.96英寸 SSH1305控制芯片的I2C总线专用驱动程序
//单片机适用于4~12MHz时钟的IO端口模拟I2C总线
//需要与I2CBUS.H文件放在同一文件夹中
//使用前需要在I2CBUS.H文件中修改以下程序中的4处IO端口号和模式的设置
********************************************************************/
#include "ASCII.h" //ASCII码取模表
#include "CC.h" 	 //汉字取模表
#include "PIC1.h" 	//图片取模表

#define OLED12864_ADD 	0x78 //I2C地址（禁止修改）
#define COM 		0x00  // OLED12864 指令（禁止修改）
#define DAT 		0x40  // OLED12864 数据（禁止修改）

/**********************************************************************************************/
void OLED_init (void){//OLED屏初始化程序（全面设置控制芯片各种参数）
	unsigned char buf[]={
		0xae,//0xae:关显示，0xaf:开显示
		0x00,0x10,//开始地址（双字节）       
		0xd5,0x80,//显示时钟频率？
		0xa8,0x3f,//复用率？
		0xd3,0x00,//显示偏移？
		0XB0,//写入页位置（0xB0~7）
		0x40,//显示开始线
		0x8d,0x14,//VCC电源
		0xa1,//设置段重新映射？
		0xc8,//COM输出方式？
		0xda,0x12,//COM输出方式？
		0x81,0xff,//对比度，指令：0x81，数据：0~255（255最高）
		0xd9,0xf1,//充电周期？
		0xdb,0x30,//VCC电压输出
		0x20,0x00,//水平寻址设置
		0xa4,//0xa4:正常显示，0xa5:整体点亮
		0xa6,//0xa6:正常显示，0xa7:反色显示
		0xaf//0xae:关显示，0xaf:开显示
	}; //
	I2C_SUB_WRITE_STR(OLED12864_ADD,COM,buf,28);
}
/**********************************************************************************************/
void OLED_LIT (unsigned char x){//OLED屏亮度设置（0~255）
	I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,0x81);
	I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,x);//亮度值
}
/**********************************************************************************************/
void OLED_ON (void){//OLED屏开显示
	unsigned char buf[3]={0xaf,0x8d,0x14};//其中的0xaf是开显示，0x8d,0x14是开供电
	I2C_SUB_WRITE_STR(OLED12864_ADD,COM,buf,3);//发送指令
}
void OLED_OFF (void){//OLED屏关显示
	unsigned char buf[3]={0xae,0x8d,0x10};//其中的0xae是关显示，0x8d,0x10是关供电
	I2C_SUB_WRITE_STR(OLED12864_ADD,COM,buf,3);//发送指令
}
/**********************************************************************************************/
void OLED_CLR(void){//清屏操作
	unsigned char j,t;
	OLED_OFF(); //关显示（清屏之前先关显示，防止出现扫描现象）
	for(t=0;t<8;t++){
		I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,0xB0+t); 	//页地址（从0xB0到0xB7）
		I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,0x10); //起始列地址的高4位
		I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,0x00);	//起始列地址的低4位
		for(j=0;j<128;j++){	//整页内容填充
 			I2C_SUB_WRITE_BYTE(OLED12864_ADD,DAT,0); //循环写入数值0即清空显示内容
 		}
	}
	OLED_ON();//开显示开供电
}
/**********************************************************************************************/
//【ASCII字符】8*16单个字节发送
//调用方法：OLED_ASCII_0816(字符起始行位置0~7,左起列位置0~127,'ASCII编号');
//取模大小为8*16，取模方式为“从左到右从上到下”“纵向8点下高位”
void OLED_ASCII_0816(	unsigned char x, //显示字的页坐标（从0到7）每行8像素
											unsigned char y, //显示字的列坐标（从0到127）
											unsigned int w){ //ASCII编号
	unsigned char t;//用于暂时算法的变量
	for(t=0;t<2;t++){//循环切换上下2行
		I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,(0xb0+x+t)); //页地址（从0xB0到0xB7）
		I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,(y/16+0x10)); //起始列地址的高4位
		I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,y%16);	//起始列地址的低4位
 		I2C_SUB_WRITE_STR(OLED12864_ADD,DAT,&ASCII[(w*16)+(t*8)-512],8);//为了和ASII表对应要减512
	}
}
/**********************************************************************************************/
//【ASCII字符】8*16多个字节发送
//调用方法：OLED_ASCII_0816_STR(字符起始行位置0~7,左起列位置0~127,"ASCII编号");
//取模大小为8*16，取模方式为“从左到右从上到下”“纵向8点下高位”
void OLED_ASCII_0816_STR(unsigned char x,unsigned char y,unsigned char *str){
		unsigned char r=0;
		while(*str != '\0'){ //判断是否发送完成
				OLED_ASCII_0816(x,(r*8)+y,*str++);//8*16单个字节发送
				r++;//偏移到下一个字符
    }	
		*str = 0;//指针清0
}
/**********************************************************************************************/
//【GBK汉字字符】16*16单个字节发送
//调用方法：OLED_GBK_1616(字符起始行位置0~7,左起列位置0~127,'汉字内码');
//取模大小为16*16，取模方式为“从左到右从上到下”“纵向8点下高位”
void OLED_GBK_1616(	unsigned char x, //显示汉字的页坐标（从0xB0到0xB7）（此处不可修改）
										unsigned char y, //显示汉字的列坐标（从0到127）
										unsigned int w){ //要显示汉字的序号（按取模时的汉字先后顺序）
		unsigned char t;//用于暂时算法的变量
		for(t=0;t<2;t++){ //循环切换上下2行
				I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,0xb0+x+t); //页地址（从0xB0到0xB7）
				I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,y/16+0x10); //起始列地址的高4位
				I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,y%16);	//起始列地址的低4位
				I2C_SUB_WRITE_STR(OLED12864_ADD,DAT,&GB_16[(w*32)+(t*16)],16);
		}		
}
/**********************************************************************************************/
//【图片】128*64图片发送
//调用方法：OLED_BMP_12864();
//取模大小为128*64，取模方式为“从左到右从上到下”“纵向8点下高位”
void OLED_BMP_12864_PIC1(void){ //要显示汉字的序号（按取模时的汉字先后顺序）
	unsigned char m;
	for(m=0;m<8;m++){//循环切换8行
		I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,0xb0+m); //页地址
		I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,0x10); //起始列地址的高4位
		I2C_SUB_WRITE_BYTE(OLED12864_ADD,COM,0x00);	//起始列地址的低4位
		I2C_SUB_WRITE_STR(OLED12864_ADD,DAT,&PIC1[m*128],128);//写入图片的8像素数据
	}		
}
/**********************************************************************************************/

