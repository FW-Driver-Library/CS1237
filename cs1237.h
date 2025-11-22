#ifndef __CS1237_H__
#define __CS1237_H__

#include <stdio.h>
#include <intrins.h>
#include "delay.h"


void cs1237_init(void);
void SDA_IN(void);
void SDA_OUT(void);
void NOP_5(void);
void SCK_up(void);
void SCK_down(void);
void one_clk(void);
void delay_500us(volatile unsigned char a);
long cs1237_average_value(void);
long cs1237_average_value();//10次ＡＤ求平均值


//配置CS1237芯片
void Con_CS1237(void);
//读取芯片的配置数据
unsigned char Read_CON(void);
//读取ADC数据
long Read_CS1237(void);
//long Read_CS1237(long last_dat);
//初始化ADC相关参数
void Init_CS1237(void);
//下面这个程序负责读取出最终ADC数据
long Read_18Bit_AD(void);
//CS1237进入低功耗模式
void CS1237_Power_Down(void);

long Read_20Bit_AD(void);
long ad_value10(void);

#endif
