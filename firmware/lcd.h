 /***********************************************************
  *   Program:    LCD driver header
  *   Created:    27.8.99 20:26
  *   Author:     Brajer Vlado
  *                 vlado.brajer@kks.s-net.net
  *   Comments:   functions & definitions
  ************************************************************/
// LCD is connected on PORTA in 4bit mode
#include <avr/io.h>
//#include <stdio.h>
//#include <stdarg.h>
#include "LCDsettings.h"
#include "avrcommon.h"

typedef char byte;

void lcd_delay(unsigned int p);
void lcd_cls();
void lcd_home();
void lcd_control(byte disonoff, byte curonoff, byte curblink);
void lcd_goto(unsigned char pos);
void lcd_putch(unsigned char data);
void lcd_putstr( char *data);
void printbin(unsigned char x);
void printhex(unsigned char i);
void print2(unsigned int x);
void print3(unsigned int x);
void print5(unsigned int x);
void lcd_init(void);


#define toggle_E() SetBit(LCDStrobe, LCDPort);NOP();ClearBit(LCDStrobe, LCDPort)

#ifndef SendNibble 
  #warning  "*** using default SendNibble definition ***"
  #define SendNibble(A) LCDPort=(A); toggle_E()
#endif
