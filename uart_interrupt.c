//UART_INTERRUPT.C
#include <LPC21xx.h>
#include "header.h"
extern char a[30];
extern volatile unsigned char flag;
void uart0_handler(void) __irq
{
static unsigned int i=0;
unsigned char ch;
unsigned int v;
v=U0IIR;
v &= 0x0E;
if(v==0x04 || v==0x0C)
{
ch=U0RBR;
if(ch=='\r' || ch=='\n'){ }
else if(flag==0)
{
a[i++]=ch;
if(i==12)
{
a[i]='\0';
i=0;
flag=1;
}
}
}
VICVectAddr=0;
}

void config_uart0(void)
{
VICIntSelect=0;
VICVectCntl1=6|(1<<5);
VICVectAddr1=(unsigned int)uart0_handler;
VICIntEnable=1<<6;
U0IER=1;
}
