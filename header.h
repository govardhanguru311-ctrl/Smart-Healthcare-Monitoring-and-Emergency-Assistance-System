#include <LPC21xx.H>
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short int u16;
typedef short int s16;
#define max_write 0xAE
#define max_read 0xAF
extern void lcd_init(void);
extern void lcd_cmd(unsigned int cmd);
extern void lcd_data(unsigned char data);
extern void lcd_string(char *ptr);
extern void lcd_integer(int num);
extern void lcd_float(float f);
extern void uart0_init(unsigned int baud);
extern void uart0_tx(unsigned char data);
extern unsigned char uart0_rx(void);
extern void uart0_tx_string(char *ptr);
extern void uart0_rx_string(signed char *p,signed int max_size);
extern void uart0_tx_integer(signed int num);
extern void i2c_init(void);
extern void i2c_send(u8 sa,u8 mr,u8 data);
extern u8 i2c_receive(u8 sa, u8 mr);
extern void i2c_read_buf(u8 sa,u8 mr,u8 *buf,u8 len);
extern void delay_ms(unsigned int data);
extern void max_init(void);
extern void adc_init(void);
extern unsigned int adc_read(unsigned int ch_num);
extern void rtc_init(void);
extern void rtc_get_time(unsigned int *h,unsigned int *m,unsigned int * s);
extern void rtc_get_date(unsigned int * d,unsigned int * mon,unsigned int * y);
extern float read_temp(void);
#define REG_FIFO_WR_PTR 0X04
#define REG_OVF_COUNTER 0X05
#define REG_FIFO_RD_PTR 0X06
#define REG_FIFO_CONFIG 0X08
#define REG_FIFO_DATA 0X07
#define REG_MODE_CONFIG 0X09
#define REG_SP02_CONFIG 0X0A
#define REG_LED1_PA 0X0C
#define REG_LED2_PA 0X0D
#define REG_PART_ID 0XFF
typedef struct
{
u32 red;
u32 ir;
}max;
extern void max_init(void);
extern void max_reset(void);
extern void max_readfifo(max *sample);
extern u8 max_getwrite_ptr(void);
extern u8 max_getread_ptr(void);
extern void max_dump_register(void);
#define SPO2_SAMPLE_SIZE 100
extern void SpO2_Init(void);
extern void SpO2_Process(u32 red,u32 ir);
extern u8 Get_SpO2(void);
