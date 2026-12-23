//HEADER.H
#ifndef HEADER_H
#define HEADER_H
#include <LPC21xx.h>
/* Data type definitions */
typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
typedef signed char s8;
/* I2C DRIVER */
void i2c_init(void);
void i2c_write(u8 sa, u8 mr, u8 data);
u8 i2c_read(u8 sa, u8 mr);
/* RTC DRIVER */
/*void rtc_init(void);
void rtc_set_time(u8 hours, u8 minutes, u8 seconds);
void rtc_set_date(u8 date, u8 month, u8 year);
void rtc_get_time(void);
void rtc_display_time(void);*/
void rtc_init(void);
void rtc_set_time(u8,u8,u8);
void rtc_set_date(u8,u8,u8);
void rtc_get_time(void);
void rtc_get_date(void);
void rtc_display_time(void);
void rtc_send_attendance(char *);
/* DELAY DRIVER */
void delay_ms(unsigned int ms);
void delay_sec(unsigned int sec);
/* UART DRIVER */
void uart0_init(unsigned int baud);
void uart0_tx(unsigned char data);
unsigned char uart0_rx(void);
void uart0_tx_string(char *p);
void uart0_integer(int num);
void uart0_rx_string(char *p);
/* UART INTERRUPT */
void config_uart0(void);
void uart0_string(void) __irq;
/* LCD DRIVER */
void lcd_data(unsigned char data);
void lcd_cmd(unsigned int cmd);
void lcd_string(char *ptr);
void lcd_init(void);
/* UART INTERRUPT VARIABLES */
extern char a[30];
extern volatile unsigned char flag;
extern unsigned char hours;
extern unsigned char minutes;
extern unsigned char seconds;
extern unsigned char date;
extern unsigned char month;
extern unsigned char year;
extern unsigned char day;
#endif