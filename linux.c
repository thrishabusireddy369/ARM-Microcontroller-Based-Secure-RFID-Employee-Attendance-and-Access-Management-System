//LINUX.C
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <unistd.h>
#include <stdlib.h>
#define CARD_LENGTH 12
int main()
{
FILE *fp;
FILE *fd;
int serial_port;
char read_buf[256];
char line[128];
char card_id[20];
char time_str[20];
char date_str[20];
char s1[128];
char s2[256];
int line_index=0;
int found;
int count;
struct termios tty;
fp=fopen("data.txt","r");
if(fp==NULL)
{
perror("data.txt");
return 1;
}
fd=fopen("p1","a+");
if(fd==NULL)
{
perror("p1");
fclose(fp);
return 1;
}
serial_port=open("/dev/ttyUSB0",O_RDWR | O_NOCTTY);
if(serial_port<0)
{
perror("Serial port opening failed");
fclose(fp);
fclose(fd);
return 1;
}
if(tcgetattr(serial_port,&tty)!=0)
{
perror("tcgetattr");
return 1;
}
tty.c_cflag &= ~PARENB;
tty.c_cflag &= ~CSTOPB;
tty.c_cflag &= ~CSIZE;
tty.c_cflag |= CS8;
tty.c_cflag &= ~CRTSCTS;
tty.c_cflag |= CREAD | CLOCAL;
tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
tty.c_iflag &= ~(IXON | IXOFF | IXANY);
tty.c_iflag &= ~(IGNBRK | BRKINT | PARMRK |
ISTRIP | INLCR | IGNCR | ICRNL);
tty.c_oflag &= ~OPOST;
tty.c_cc[VTIME]=1;
tty.c_cc[VMIN]=0;
cfsetispeed(&tty,B9600);
cfsetospeed(&tty,B9600);
if(tcsetattr(serial_port,TCSANOW,&tty)!=0)
{
perror("tcsetattr");
return 1;
}
printf("\n****************************\n");
printf(" LINUX RFID ATTENDANCE SYSTEM\n");
printf("****************************\n");
printf("Waiting for RFID cards...\n");
while(1)
{
int n=read(serial_port,read_buf,sizeof(read_buf));
if(n<0)
{
if(errno==EINTR)
continue;
perror("Serial read error");
continue;
}
for(int i=0;i<n;i++)
{
char ch=read_buf[i];
if(ch=='\r' || ch=='\n')
{
if(line_index==0)
continue;
line[line_index]='\0';
line_index=0;
if(sscanf(line,"CARD,%12[^,],%19[^,],%19s",card_id,time_str,date_str)!=3)
{
continue;
}
if(strlen(card_id)!=CARD_LENGTH)
continue;
printf("\nCard detected: %s\n",card_id);
found=0;
count=0;
rewind(fp);
while(fgets(s1,sizeof(s1),fp)!=NULL)
{
s1[strcspn(s1,"\r\n")]='\0';
if(strstr(s1,card_id)!=NULL)
{
found=1;
break;
}
}
if(found==0)
{
printf("Unauthorized card: %s\n",card_id);
continue;
}
fflush(fd);
//fclose(fd);
FILE *check=fopen("p1","r");
if(check!=NULL)
{
while(fgets(s2,sizeof(s2),check)!=NULL)
{
if(strstr(s2,card_id)!=NULL)
count++;
}
fclose(check);
}
fseek(fd,0,SEEK_END);
if(count%2==0)
{
fprintf(fd,"%s IN-TIME %s %s\n",s1,time_str,date_str);
printf("IN TIME recorded\n");
}
else
{
fprintf(fd,"%s OUT-TIME %s %s\n",s1,time_str,date_str);
printf("OUT TIME recorded\n");
}
fflush(fd);
printf("Date: %s\n",date_str);
printf("Time: %s\n",time_str);
printf("Attendance saved successfully....\n");
}
else
{
if(line_index<sizeof(line)-1)
{
line[line_index++]=ch;
}
else
{
line_index=0;
}
}
}
}
close(serial_port);
fclose(fp);
fclose(fd);
return 0;
}