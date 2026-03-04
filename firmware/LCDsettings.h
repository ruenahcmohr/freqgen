



#define SendNibble(A) LCDPort=(A); toggle_E()

//#define SendNibble(A) LCDPort=((LCDPort & 0xF0) | ((A) & 0x0F)); toggle_E()

#define LCDDDR            DDRB
#define LCDPort           PORTB

// RS is within the byte sent
// Strobe is the bit of the port.

#define LCDRS             5
#define LCDStrobe         4


