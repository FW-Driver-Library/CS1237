/*****************************************
*        CS1237                          *
author:owen
time :2024.6.15
*                                        *
*****************************************/

#include <SN8F5708.H>
#include <stdio.h>
#include <intrins.h>
#include "cs1237.h"
#include "delay.h"


//#ifdef USER_CS1237  
//#define ADC_Bit  24 //ADC有效位数，带符号位 最高24位
//#define CS_CON  0X20   //01010000 芯片地配置 内部REF 输出640HZ PGA=1 通道A   
#define CS_CON  0X10   //00010000 芯片地配置 内部REF 输出40HZ PGA=1 通道A   

sbit SDA = P2^3;//数据对应IO口  
sbit SCK = P5^1;//时钟对应IO口



void cs1237_init(void)
{

	P2UR |= 1 << 3;  //p5.2  输入
	P2M &= ~(1 << 3);
	
	P5UR &= ~(1 << 1);//p5.1 输出
	P5M |= 1 << 1;
}


void SDA_IN(void)
{
	P2UR |= 1 << 3;   //p5.2  输入
	P2M &= ~(1 << 3);
	
}
void SDA_OUT(void)
{
	P2UR &= ~(1 << 3);//p5.2 输出
	P2M |= 1 << 3;
}
void NOP_5(void)
{
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
}
void one_clk(void)
{
	SCK = 1;
	delay_us2(1);
	SCK = 0;
	delay_us2(1);
}
void SCK_up(void)
{
	SCK = 1;
	delay_us2(1);
}
void SCK_down(void)
{
	SCK = 0;
	delay_us2(1);
}

//配置CS1237芯片
void Con_CS1237(void)
{
	unsigned char i;
	unsigned char con_dat,tem;

	con_dat = CS_CON;
	tem  = 0x65;
	SDA_OUT();
	SCK = 0;//时钟拉低
	SDA = 1;
	SDA_IN();
	while(SDA);
	SDA_OUT();
	for(i=0;i<29;i++)// 1 - 29CLK
	{
		one_clk();
	}
	
	SCK_up();
	SDA = 1;
	SCK_down(); //30CLK
	
	SCK_up();
	SDA = 1;
	SCK_down(); //31CLK
	
	SCK_up();
	SDA = 0;
	SCK_down(); //32CLK
	
	SCK_up();
	SDA = 0;
	SCK_down(); //33CLK
	
	SCK_up();
	SDA = 1;
	SCK_down(); //34CLK
	
	SCK_up();
	SDA = 0;
	SCK_down(); //35CLK
	
	SCK_up();
	SDA = 1;
	SCK_down(); //36CLK
	
	one_clk();  //37CLK
	
	for(i=0;i<8;i++)// 38 - 45个脉冲了，写8位数据
	{
		SCK_up();
		if(con_dat&0x80)SDA = 1;
		else SDA = 0;	
		con_dat <<= 1;
		SCK_down();
	}
	one_clk(); //46个脉冲拉高数据引脚
}

//读取芯片的配置数据
unsigned char Read_CON(void)
{
	unsigned char i;
	unsigned char dat=0,tem;//读取到的数据
	tem = 0x56;
	dat = 0;
	SDA_OUT();
	SCK = 0;//时钟拉低
	SDA = 1;
	SDA_IN();
	while(SDA);
	
	for(i=0;i<29;i++)// 1 - 29
	{
		one_clk();
	}
	SDA_OUT();
	
	SCK_up();
	SDA = 1;
	SCK_down(); //30CLK
	
	SCK_up();
	SDA = 0;
	SCK_down(); //31CLK
	
	SCK_up();
	SDA = 1;
	SCK_down(); //32CLK
	
	SCK_up();
	SDA = 0;
	SCK_down(); //33CLK
	
	SCK_up();
	SDA = 1;
	SCK_down(); //34CLK
	
	SCK_up();
	SDA = 1;
	SCK_down(); //35CLK
	
	SCK_up();
	SDA = 0;
	SCK_down(); //36CLK
	
	SDA = 1;
	one_clk();  //37CLK
	
	SDA_IN();
	for(i=0;i<8;i++)// 38 - 45个脉冲了，读取数据
	{
		one_clk();
		dat <<= 1;
		if(SDA == 1)dat++;
	}
	one_clk();//46个脉冲拉高数据引脚
	SDA_OUT();
	SDA = 1;//端口锁存1，51必备
	SCK = 0;//时钟拉低
	return dat;
}
//读取ADC数据，返回的是一个有符号数据
long Read_CS1237(void)
{
	unsigned char i;
	long dat=0;//读取到的数据
	unsigned char count_i=0;//溢出计时器
	IEN4 &= ~(1 << 6);    //关闭外部中断使能控制位
	SDA_IN();
	for(i=0;i<24;i++)//获取24位有效转换
	{
		dat <<= 1;	
		SCK = 1;
		NOP_5();
		if(SDA == 1)dat++;		
		SCK = 0;
		NOP_5();
	}
	one_clk(); //25

	one_clk();//26

	one_clk();//27

	SDA_OUT();
	SDA = 1;//端口锁存1，51必备
	SCK = 0;//时钟拉低

	IEN4 |= 1 << 6;    //关闭外部中断使能控制位
	SDA_IN();
	return dat;
}


//初始化ADC相关参数
void Init_CS1237(void)
{
	uint8_t con_data = 0;
//	EAL = 0;
	while(1)
	{	
		Con_CS1237();//配置CS1237  
		//通道切换后模拟所需得建立时间2ms
		//PGA/速率切换后模拟所需的建立时间0.8us
		//数据建立时DOUT保持高电平的时间10Hz->300ms,40Hz->75ms;640Hz->6.25ms;1280Hz->3.125ms;
//		delay_ms(2);
		delay_ms(10);
		con_data = Read_CON();
		if(con_data == CS_CON)
		{
			SDA_IN();
			break;
		}
	}
//	EAL = 1;
}

//long sum_1, av_dat,min_1 = 0xffff,max_1 = 0x00,ad_dat[7];
//uint8_t ad_n = 0x00;
//long ad_value10(void)
//{
//	long i_ad = 0;	
//	i_ad = Read_CS1237();
//	ad_dat[ad_n] = i_ad;
//	if(max_1<i_ad) max_1=i_ad;//求最大
//  	if(min_1>i_ad) min_1=i_ad;//求最小
//	ad_n++;
//	if(ad_n == 7)
//	{
//		ad_n = 0;
//		sum_1 = ad_dat[0] + ad_dat[1] + ad_dat[2] + ad_dat[3] + ad_dat[4] + ad_dat[5] + ad_dat[6] ;
//		av_dat = (sum_1 - max_1 - min_1) / 5;
//		sum_1 = 0;
//		min_1 = 0xffff;
//		max_1 = 0x00;
//	}
//	return(av_dat);
//}


//long ad_value10(void)
//{
//	uint8_t ad_n=0;
//	long sum_1=0;
//	long min_1=0xffff;
//	long max_1=0;
//	long av_dat=0;
//	long ad_data[10]; //定义无符号整形数组
//	for(ad_n=0;ad_n<10;ad_n++)
//	{
//		ad_data[ad_n]=Read_CS1237();		//调用AD转换并赋值
//		if(max_1<ad_data[ad_n]) max_1=ad_data[ad_n];//求最大
//		if(min_1>ad_data[ad_n]) min_1=ad_data[ad_n];//求最小
//		sum_1+=ad_data[ad_n];//求和
//		delay_us(100);
//	}	
//	av_dat=(sum_1-min_1-max_1)/8;//去掉最大值，去掉最小值，求平均
//	return(av_dat);        //返回平均值	

//}



//#endif


