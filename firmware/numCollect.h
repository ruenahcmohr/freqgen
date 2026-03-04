#ifndef __numCollect_h
  #define __numCollect_h

  #define BS 0x08
  #define limit(v,l,h)        (((v) > (h)) ? (h) : ((v) < (l)) ? (l) : (v))

  unsigned char collectDig(char c) ;
  void processString(unsigned char *in) ;
  extern void updateDisplay(unsigned char *in);

  volatile double value;
  unsigned char  valueReady;
  
#endif
