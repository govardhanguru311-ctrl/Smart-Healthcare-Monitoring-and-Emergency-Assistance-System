#include <LPC21xx.h>
#include"header.h"
void lcd_data(unsigned char data)
{
unsigned int temp;
IOCLR1=0XFE<<16;
temp=(data & 0XF0)<<16;
IOSET1=temp;
IOSET1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;
IOCLR1=0XFE<<16;
temp=((data & 0X0F)<<20);
IOSET1=temp;
IOSET1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;
}
void lcd_cmd(unsigned int cmd)
{
unsigned int temp;
IOCLR1=0XFE<<16;
temp=((cmd & 0XF0)<<16);
IOSET1=temp;
IOCLR1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;
IOCLR1=0XFE<<16;
temp=((cmd & 0X0F)<<20);
IOSET1=temp;
IOCLR1=1<<17;
IOCLR1=1<<18;
IOSET1=1<<19;
delay_ms(2);
IOCLR1=1<<19;
}
void lcd_init()
{
IODIR1=0XFE<<16;
PINSEL2|=0X0;
lcd_cmd(0x02);
lcd_cmd(0x28);
lcd_cmd(0x0E);
lcd_cmd(0x01);
}
 void lcd_string(char *ptr)
 {
 while(*ptr!=0)
 {
 lcd_data(*ptr);
 ptr++;
 }
 }
 void lcd_integer(int num)
 {
 int a[10],i;
 if(num==0)
 {
 lcd_data('0');
 }
 if(num<0)
 {
 num=-num;
 lcd_data('-');
 }
 i=0;
 while(num>0)
 {
 a[i]=num%10+48;
 num=num/10;
 i++;
 }
 for(i=i-1;i>=0;i++)
 {
 lcd_data(a[i]);
 }
 }
 void lcd_float(float f)
 {
 int num;
 if(f==0)
 {
 lcd_string("0.0");
 }
 if(f<0)
 {
 lcd_data('-');
 f=-f;
 }
 num=f;
 lcd_integer(num);
 lcd_data('.');
 num=(f-num)*10;
 lcd_integer(num);
 }
