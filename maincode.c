#include <LPC21xx.H>
#include<stdio.h>
#include "header.h"
#define LED (1<<17)
//#define BUZZER (1<<18)
typedef struct
{
u32 red;
u32 ir;
}max;
max sensor;
//s16 ir_filtered;
//#define SPO2_LIMIT 95
void lcd_display(int spo2, float temp,unsigned int hh, unsigned int mm,unsigned int day, unsigned 
int month,unsigned int year);
u8 spo2 = 0;
unsigned int hh,mm,ss;
unsigned int day,month,year;
unsigned int hh12;
char a[100];
char* ampm;
char line[40];
float avg1;
int main(void)
{
char data[100];
u16 sensor_count = 0;
u16 rtc_count =0;
IODIR0=LED;
//IODIR0=BUZZER;
IOSET0=LED;
//IOCLR0=BUZZER:
uart0_init(9600);
i2c_init();
max_init();
SpO2_Init();
rtc_init();
adc_init();
read_temp();
while(1)
{
max_readfifo(&sensor);
SpO2_Process(sensor.red, sensor.ir);
spo2 = Get_SpO2();
sensor_count++;
rtc_count++;
if(sensor_count >= 100)
{
sensor_count = 0;
sprintf(data,"\r\nOxygen level:%d\r\n",spo2);
uart0_tx_string(data);
//uart0_tx_string("RTC condition entered\r\n");
rtc_count=0;
rtc_get_time(&hh,&mm,&ss);
rtc_get_date(&day,&month,&year);
ampm=(hh>=12)?"PM":"AM";
hh12=hh%12;
if(hh12==0)
hh12=12;
sprintf(line,"%02u:%02u:%02u %s %02u|%02u|%02u",hh12,mm,ss,ampm,day,month,year%100);
uart0_tx_string((unsigned char*)line);
uart0_tx_string("\r\n");
avg1=read_temp();
sprintf(a,"temperature:%.2f\r\n",avg1);
uart0_tx_string((unsigned char*)a);
if(spo2<94.1f)
{
if(spo2<90.1f)
{
 uart0_tx_string("\r\nStatus : CRITICAL ALERT!!!");
 uart0_tx_string("\r\n");
     //IOSET0=BUZZER;
     IOCLR0=LED;
 delay_ms(5);
 IOSET0=LED;
}
else if(spo2>90.1f){
uart0_tx_string("\r\nStatus : LOW OXYGEN!!!");
uart0_tx_string("\r\n");
}
}
else
{
uart0_tx_string("\r\nStatus :NORMAL");uart0_tx_string("\r\n");
}
}
delay_ms(10);
}
}
/*
void lcd_display(int spo2, float temp,unsigned int hh, unsigned int mm,unsigned int day, unsigned 
int month,unsigned int year)
{
    char row1[17];
    char row2[17];
    unsigned int h;
    char *a;
    if(hh >= 12)
        a = "PM";
    else
        a = "AM";
    h = hh%12;
    if(h== 0)
        h= 12;
    sprintf(row1, "S:%d%% T:%.1fC", spo2, temp);
    lcd_cmd(0x80);
    lcd_string("                ");
    lcd_cmd(0x80);
    lcd_string(row1);
    sprintf(row2, "%02u:%02u%s %02u/%02u/%02u",
            h, mm, a, day, month, year % 100);
    lcd_cmd(0xC0);
    lcd_string("                ");
    lcd_cmd(0xC0);
    lcd_string(row2);
}
*/
