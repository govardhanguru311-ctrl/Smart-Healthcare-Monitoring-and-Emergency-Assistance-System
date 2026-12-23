#include <LPC21xx.H>
#include "header.h"
#define RTC_PCLK 15000000UL
#define RTC_PREINT ((RTC_PCLK/32768UL)-1UL)
#define RTC_PREFRAC (RTC_PCLK-((RTC_PREINT+1UL)*32768UL))
void rtc_init(void)
{
CCR=0X02;
PREINT=RTC_PREINT;
PREFRAC=RTC_PREFRAC;
HOUR=14;
MIN=30;
SEC=0;
DOM=18;
MONTH=12;
YEAR=2026;
CCR=0X01;
}
void rtc_get_time(unsigned int *h,unsigned int *m,unsigned int * s)
{
unsigned long ct0=CTIME0;
*s=ct0&0x3F;
*m=(ct0>>8)&0x3F;
*h=(ct0>>16)&0x1F;
}
void rtc_get_date(unsigned int * d,unsigned int * mon,unsigned int * y)
{
*d=DOM;
*mon=MONTH;
*y=YEAR;
}
