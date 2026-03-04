
/**********************| THE NOVENATOR |*******************

9600 baud


bump to 8Mhz internal rc clock
Use hardware debounce filter on encoder, 10k pullup, 0.02uF cap to ground, thru 74HC14 schmitt.



PORTB 0,1,2,3  LCD data lines   "8, 9, 10, 11"
PORTB 4        LCD STB          "12"
PORTB 5        LCD RS           "13"



PORTC 0        si5351 data      "A0"
PORTC 1        si5351 clk       "A1"
PORTC 2        keyboard D0
PORTC 3        Keyboard D1
PORTC 4        keyboard D2
PORTC 5        Range D0
      
PORTC 6        Reset


PORTD 0,1      serial
PORTD 2        Keyboard strobe  "2"
PORTD 3,4      encoder channels "3, 4"
PORTD 5,       control button   "5"

PORTD 6,       Range D1
PORTD 7,       Range D2


  
  
 
*************************************************************************/
#define F_CPU 8000000UL

#include <avr/io.h>
#include "avrcommon.h"
#include <avr/interrupt.h>
#include "lcd.h"
#include "i2cmaster.h"
#include "si5351a.h"
#include "numCollect.h"
#include "usart.h"



// misc
#define OUTPUT              1
#define INPUT               0



void    Delay     (unsigned int delay);
void    LongDelay (unsigned int delay);
void    printFreq (unsigned int x, uint8_t dp, uint8_t r);
void    setRange( uint8_t r) ;
void    setUSBvalue(void);
void    updateDisplay(unsigned char *in);

volatile int8_t        KnobValue;
volatile int8_t        Redraw = 1;

unsigned char ctrlSrc = 0; // 0 is manual, 1 is usb

int      freq = 100;
int      oldfreq = 200;
int8_t   Range  = 7;
int      oldRange = 7;




int main (void) {   
 
    int16_t thisVal;              
    uint8_t rangeDp[] = {1,2,3,4,2,3,4,2};
    char    rangeC[]  = {' ',' ',' ',' ', 'k', 'k', 'k', 'M' };
    uint32_t A;
    
            
    DDRB = (OUTPUT << PB0 | OUTPUT << PB1 |OUTPUT << PB2 |OUTPUT << PB3 | OUTPUT << PB4 |OUTPUT << PB5 |INPUT << PB6 |INPUT << PB7);
    DDRC = (OUTPUT << PC0 | OUTPUT << PC1 | INPUT << PC2 | INPUT << PC3 | INPUT << PC4 | OUTPUT << PC5 | INPUT << PC6 );            
    DDRD = ( INPUT << PD0 |  INPUT << PD1 | INPUT << PD2 | INPUT << PD3 | INPUT << PD4 | INPUT << PD5 | OUTPUT << PD6 |OUTPUT << PD7);        
          
    KnobValue   = 0;
    Range       = 0;
    
    // setup encoder interrupt
    EICRA |= (1<<ISC11) | (1<<ISC10);
    EIMSK |= (1<<INT1);  
    
    //setup serial...
    USART_Init( 51 ); //9600 @ 16Mhz
    
    // setup lcd
    lcd_init(); 
    lcd_control(1,0,0);
      
    sei();  
    
    A = (long)freq;
    A *= (long)80000;
    si5351aSetFrequency(A);
    collectDig(0);
      
    while(1) {    
    
      if(HAVEDATA) { // we should do this in an interrupt so that delay loop down there won't mess things up.
        collectDig(USART_Receive());    
      }
            
      if ((freq != oldfreq) | (Range != oldRange) ) {  // change things and update screen
	lcd_cls();
	printFreq(freq,rangeDp[Range],rangeC[Range]);
	lcd_goto(0x40);
        if (ctrlSrc == 0) { lcd_putstr("    Man.");  
        }else             { lcd_putstr("    USB.");  
        }
	
	A = (long)freq;     // this will range from 100 to 1000 (4 valid digits)
        A *= (long)80000;
        si5351aSetFrequency(A);
	          
	oldfreq = freq;   
	oldRange = Range;
      }   
      
      if (valueReady != 0) {        
        setUSBvalue();
	ctrlSrc = 1;        
        valueReady = 0;
	USART_Transmit ('\n');
        collectDig(0); // reset collector
	
      }  
        
      if (IsLow(2, PIND)) {  // range key pressed.
	while(IsHigh(2, PIND));
	Delay(400); // keydown Bounce 
	if (IsLow(2, PIND))  Range = (~PINC >> 2)& 0x07;
	setRange(Range);
	while(IsLow(2, PIND));
	Delay(10000); // keyup Bounce
	oldfreq++;
        ctrlSrc = 0;  // manual
      }
      
      if (KnobValue != 0) {
        if (IsHigh(5, PIND)) {
          thisVal = KnobValue * 100;
        } else {
          thisVal = KnobValue ;
        }

        KnobValue = 0; // dont care, reset it.

        if (0) {
        } else if (( freq + thisVal ) < 100  ) { freq = 100;
        } else if (( freq + thisVal ) > 1000) {  freq = 1000;
        } else {       
          freq += thisVal;                     
        }
	ctrlSrc = 0;
      }
              
    }
     
} // end of main

//=============================| Functions |==========================


void updateDisplay(unsigned char *in){
   
  unsigned int i;
   
  USART_printstring("\r         \r");

  for ( i = 0; i < 8; i++) {
    if (0) {
    } else if (in[i] == 90) {
       break;
    } else if (in[i] == 10) {
       USART_Transmit ('.');
    } else if (in[i] == 11) {
       USART_Transmit ('k');     
    } else if (in[i] == 12) {
       USART_Transmit ('M');     
    } else {    
       USART_Transmit(in[i]+'0');
    }
  }

}


void setUSBvalue(void) {

  unsigned int newFreq; 
  unsigned char range;
   
  if (0) {
  } else if ((value >= 0.1) & (value < 1)) {
    Range = 0; newFreq = value*1000;
  } else if ((value >= 1) & (value < 10)) {
    Range = 1; newFreq = value*100;   
  } else if ((value >= 10) & (value < 100)) {
    Range = 2; newFreq = value*10;   
  } else if ((value >= 100) & (value < 1000)) {
    Range = 3; newFreq = value*1;   
  } else if ((value >= 1000) & (value < 10000)) {
    Range = 4; newFreq = value*0.1;      
  } else if ((value >= 10000) & (value < 100000)) {
    Range = 5; newFreq = value*0.01;       
  } else if ((value >= 100000) & (value < 1000000)) {
    Range = 6; newFreq = value*0.001;       
  } else if ((value >= 1000000) & (value < 10000000)) {
    Range = 7; newFreq = value*0.0001;        
  } else {
    return;
  }
  
  setRange(Range);
  freq = newFreq;

}



// knob on INT1 pin
ISR(INT1_vect) {

      if (IsLow(4, PIND)) {
	KnobValue++;
      } else {
	KnobValue--;
      }
 
}


void printFreq(unsigned int x, uint8_t dp, uint8_t r) {
  unsigned int y;
  if (x<=1000)   {
  
    y=x/1000;lcd_putch(y+0x30);x-=(y*1000);
    
    if(dp == 1) lcd_putch('.');    
    y=x/100;lcd_putch(y+0x30);x-=(y*100);
    
    if(dp == 2) lcd_putch('.');
    y=x/10;lcd_putch(y+0x30);x-=(y*10);
    
    if(dp == 3) lcd_putch('.');
    lcd_putch(x+0x30);
    
    if (r != ' ') lcd_putch(r);
    lcd_putch('H');
    lcd_putch('z');
  }
  else lcd_putstr("Err");
}




void setRange( uint8_t r) {
  if (r & 0x01) SetBit(5, PORTC); else ClearBit(5, PORTC);
  if (r & 0x02) SetBit(6, PORTD); else ClearBit(6, PORTD);
  if (r & 0x04) SetBit(7, PORTD); else ClearBit(7, PORTD);
}

void Delay(unsigned int delay) {
  unsigned int x;
  for (x = delay; x != 0; x--) {
    asm volatile ("nop"::); 
  }
}

void LongDelay(unsigned int delay) {
 unsigned int x;
 for (x = delay; x != 0; x--)  
   Delay(65535);
}




