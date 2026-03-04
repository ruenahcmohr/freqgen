// []-------------------------------------------------------------------------[]
//      Copyright(c) 2005 Electronic Device Services (2014)
//      
//      transimtter.h
//
//      Modified from source by, Brajer Vlado (vlado.brajer@kks.s-net.net)
// []-------------------------------------------------------------------------[]

#include <avr/io.h>
//#include <compat/deprecated.h>
#include "lcd.h"

void lcd_delay(unsigned int p) {
  unsigned int i;
  unsigned int j;
  for(i=0;i<p;i++)
    for (j=600; j!=0; j--)
      NOP();
}

void SendCommand(unsigned char c) {  // 4 bit mode is msb first
  SendNibble(c >> 4);  
  SendNibble(c & 0x0F); 
}

void SendData(unsigned char c) {
  SendNibble((c >> 4)   | (1<<LCDRS)); 
  SendNibble((c & 0x0F) | (1<<LCDRS)); 
}


/*-----------------27.5.99 20:30--------------------
 *  Display initialization
 *--------------------------------------------------*/
void lcd_init(void) {
  LCDDDR = 0xff;
  lcd_delay(1000);
  SendNibble( 0x03);  lcd_delay(500);
  SendNibble( 0x03);  lcd_delay(100);
  SendNibble( 0x03);  lcd_delay(100);
  SendNibble( 0x02);  lcd_delay(100);   
  SendNibble( 0x02);  lcd_delay(100);                 
  SendNibble( 0x08);  lcd_delay(100);
  SendNibble( 0x00); 
  SendNibble( 0x0F);  lcd_delay(100);
  SendNibble( 0x00); 
  SendNibble( 0x06);  lcd_delay(100);
  lcd_cls();
}


/*-----------------27.5.99 20:33--------------------
 *  Clear display
 *--------------------------------------------------*/
void lcd_cls() {
  SendCommand(0x01);
  lcd_delay(100);
}

/*-----------------27.5.99 20:33--------------------
 *  Home position
 *--------------------------------------------------*/
void lcd_home() {
  SendCommand(0x02);
  lcd_delay(100);
}


/*-----------------27.5.99 20:33--------------------
 *  LCD & Cursor control (Blinking, ON/OFF,...)
 *--------------------------------------------------*/
void lcd_control(char disonoff, char curonoff, char curblink){ 
  char temp;
   
  temp=0x08;
  
  if (disonoff!=0) temp|=0x04;
  if (curonoff!=0) temp|=0x02;
  if (curblink!=0) temp|=0x01;
  
  SendCommand(temp);
  
  lcd_delay(10);
}

/*-----------------27.5.99 20:31--------------------
 *  Goto position   (0x00 - 1.row, 1.col)
 *                  (0x40 - 1.row, 2.col)
 *--------------------------------------------------*/
void lcd_goto(unsigned char pos) {
  SendCommand(pos | 0x80);
  lcd_delay(10);
}

/*-----------------27.5.99 20:31--------------------
 *  Put character on LCD
 *--------------------------------------------------*/
void lcd_putch(unsigned char data) { 
  SendData(data);
  lcd_delay(10);
}

//////////////////////////////////////////////
// from here its high level stuff.
//////////////////////////////////////////////


/*-----------------27.5.99 20:30--------------------
 *  Display null terminated string
 *--------------------------------------------------*/
void lcd_putstr(char *data) {
    while(*data) {
        lcd_putch(*data);
        data++;
    }
}

/*-----------------27.5.99 20:29--------------------
 *  Display 8bit bin value
 *--------------------------------------------------*/
void printbin(unsigned char x) {
  unsigned char i;
  for (i=128;i>0;i>>=1)  {
    if ((x&i)==0) lcd_putch('0');
    else lcd_putch('1');
  }
}

/*-----------------1.6.99 16:39---------------------
 *  Display byte in hex
 *--------------------------------------------------*/
void printhex(unsigned char i) {
    unsigned char hi,lo;

    hi=i&0xF0;               // High nibble
    hi=hi>>4;
    hi=hi+'0';
    if (hi>'9')
        hi=hi+7;

    lo=(i&0x0F)+'0';         // Low nibble
    if (lo>'9')
        lo=lo+7;

    lcd_putch(hi);
    lcd_putch(lo);
}

/*-----------------28.08.99 23:00-------------------
 *   Display 0-99
 * --------------------------------------------------*/
void print2(unsigned int x) {
  unsigned int y;
  if (x<100)     {
      y=x/10;lcd_putch(y+0x30);x-=(y*10);
      lcd_putch(x+0x30);
    }
  else lcd_putstr("Err");
}

/*-----------------27.5.99 20:29--------------------
 *  Display 0-999 unsigned char or int (8 or 16bit)
 *--------------------------------------------------*/
void print3(unsigned int x) {
  unsigned int y;
  if (x<1000)   {
    y=x/100;lcd_putch(y+0x30);x-=(y*100);
    y=x/10;lcd_putch(y+0x30);x-=(y*10);
    lcd_putch(x+0x30);
  }
  else lcd_putstr("Err");
}

/*-----------------27.5.99 20:30--------------------
 *  Display integer 0-65535 (16bit)
 *--------------------------------------------------*/
void print5(unsigned int x) {
  unsigned int y;
  if (x<65536)   {
    y=x/10000;lcd_putch(y+0x30);x-=(y*10000);
    y=x/1000;lcd_putch(y+0x30);x-=(y*1000);
    y=x/100;lcd_putch(y+0x30);x-=(y*100);
    y=x/10;lcd_putch(y+0x30);x-=(y*10);
    lcd_putch(x+0x30);
  }
  else lcd_putstr("Err");
}

