//MAIN.C
#include <LPC21xx.h>
#include <string.h>
#include "header.h"
#define led (1<<17)
char a[30];
volatile unsigned char flag=0;
unsigned char a1[4][30]= {
"4900C8FDDCA0",
"4900C90233B2",
"0200105B3C75",
"4900C8E53F5B"
};
void send_attendance_record(char *id)
{
rtc_get_time();
rtc_get_date();
uart0_tx_string("CARD,");
uart0_tx_string(id);
uart0_tx(',');
uart0_tx((hours>>4)+'0');
uart0_tx((hours&0x0F)+'0');
uart0_tx(':');
uart0_tx((minutes>>4)+'0');
uart0_tx((minutes&0x0F)+'0');
uart0_tx(':');
uart0_tx((seconds>>4)+'0');
uart0_tx((seconds&0x0F)+'0');
uart0_tx(',');
uart0_tx((date>>4)+'0');
uart0_tx((date&0x0F)+'0');
uart0_tx('/');
uart0_tx((month>>4)+'0');
uart0_tx((month&0x0F)+'0');
uart0_tx('/');
uart0_tx((year>>4)+'0');
uart0_tx((year&0x0F)+'0');
uart0_tx_string("\r\n");
}
int main()
{
int i,flag3;
char id[30];
IODIR0 |= led;
IOSET0 = led;
uart0_init(9600);
config_uart0();
rtc_init();
//set rtc values only onetime....
/*rtc_set_time(0x12, 0x08, 0x00);
rtc_set_date(0x16, 0x12, 0x26);
rtc_set_day(0x04);*/
uart0_tx_string("\r\n****************************\r\n");
uart0_tx_string(" RFID ATTENDANCE SYSTEM\r\n");
uart0_tx_string("****************************\r\n");
uart0_tx_string("DS3231 RTC INITIALIZED\r\n");
uart0_tx_string("-----------------------------\r\n");
while(1)
{
if(flag==1)
{
strcpy(id,a);
flag3=0;
for(i=0;i<4;i++)
{
if(strcmp(a1[i],id)==0)
{
flag3=1;
break;
}
}
send_attendance_record(id);
uart0_tx_string("\r\n");
uart0_tx_string("Scanned ID: ");
uart0_tx_string(id);
uart0_tx_string("\r\n");
rtc_display_time();
if(flag3==1)
{
uart0_tx_string("Status: Authorized\r\n");
uart0_tx_string("Attendance saved successfully\r\n");
}
else
{
uart0_tx_string("Status: Unauthorized\r\n");
IOCLR0=led;
delay_ms(1000);
IOSET0=led;
}
uart0_tx_string("-----------------------\r\n");
flag=0;
}
}
}