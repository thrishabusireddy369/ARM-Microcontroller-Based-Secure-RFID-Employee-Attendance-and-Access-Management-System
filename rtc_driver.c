//RTC_DRIVER.C
#include <LPC21xx.h>
#include "header.h"
#define RTC_W 0xD0
#define RTC_R 0xD1
u8 hours,minutes,seconds;
u8 date,month,year,day;
void rtc_init(void)
{
i2c_init();
}
void rtc_set_time(u8 hours,u8 minutes,u8 seconds)
{
i2c_write(RTC_W,0x00,seconds&0x7F);
i2c_write(RTC_W,0x01,minutes&0x7F);
i2c_write(RTC_W,0x02,hours&0x3F);
}
void rtc_set_date(u8 date,u8 month,u8 year)
{
i2c_write(RTC_W,0x04,date);
i2c_write(RTC_W,0x05,month);
i2c_write(RTC_W,0x06,year);
}
void rtc_set_day(u8 day)
{
if(day>=1 && day<=7)
i2c_write(RTC_W,0x03,day);
}
void rtc_get_time(void)
{
seconds=i2c_read(RTC_R,0x00);
minutes=i2c_read(RTC_R,0x01);
hours=i2c_read(RTC_R,0x02);
seconds &= 0x7F;
minutes &= 0x7F;
hours &= 0x3F;
}
void rtc_get_date(void)
{
day=i2c_read(RTC_R,0x03);
date=i2c_read(RTC_R,0x04);
month=i2c_read(RTC_R,0x05);
year=i2c_read(RTC_R,0x06);
day &= 0x07;
date &= 0x3F;
month &= 0x1F;
}
void rtc_display_day(void)
{
switch(day)
{
case 1:
uart0_tx_string("SUNDAY");
break
case 2:
uart0_tx_string("MONDAY");
break
case 3:
uart0_tx_string("TUESDAY");
break;
case 4:
uart0_tx_string("WEDNESDAY");
break;

case 5:
uart0_tx_string("THURSDAY");
break;
case 6:
uart0_tx_string("FRIDAY");
break;
case 7:
uart0_tx_string("SATURDAY");
break;
default:
uart0_tx_string("INVALID");
break;
}

void rtc_display_time(void)
{
rtc_get_time();
rtc_get_date();
uart0_tx_string("TIME      : ");
uart0_tx((hours>>4)+'0');
uart0_tx((hours&0x0F)+'0');
uart0_tx(':');
uart0_tx((minutes>>4)+'0');
uart0_tx((minutes&0x0F)+'0');
uart0_tx(':')
uart0_tx((seconds>>4)+'0');
uart0_tx((seconds&0x0F)+'0');
uart0_tx_string("\r\n");
uart0_tx_string("DATE      : ");
uart0_tx((date>>4)+'0');
uart0_tx((date&0x0F)+'0');
uart0_tx('/')
uart0_tx((month>>4)+'0');
uart0_tx((month&0x0F)+'0');
uart0_tx('/');
uart0_tx((year>>4)+'0');
uart0_tx((year&0x0F)+'0');
uart0_tx_string("\r\n");
uart0_tx_string("DAY       : ");
rtc_display_day();
uart0_tx_string("\r\n");
}