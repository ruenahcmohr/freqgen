#this makefile is helped in part by https://github.com/libopencm3/libopencm3-examples/blob/master/examples/Makefile.rules

#what is the main file 
BINARY = program
#OBJS = $(BINARY).o $(HL_LIBS:.c=.o)

CFILES = $(wildcard *.c)
AFILES = $(wildcard *.s)
HFILES = $(wildcard *.h)
OBJS =  $(CFILES:%.c=%.o)
OBJS += $(AFILES:%.s=%.o)

#LibopenCM3 location
#libopenCM3Path =/usr/lib/arm

#SRCLIBDIR = $(libopenCM3Path)
INCLUDE_DIR = /usr/lib/avr/include
#LIB_DIR = $(libopenCM3Path)/lib


#OPENOCD_SCRIPTS_DIR = /usr/share/openocd/scripts

######Device specific things
DEVICE = atmega88p
F_CPU  = 8000000

#toolchainPath ?= /usr/bin/

PREFIX		?= avr
CC		:= $(PREFIX)-gcc
LD		:= $(PREFIX)-gcc
AR		:= $(PREFIX)-ar
AS		:= $(PREFIX)-as
OBJCOPY		:= $(PREFIX)-objcopy
OBJDUMP		:= $(PREFIX)-objdump
GDB		:= $(PREFIX)-gdb

########## GCC C FLAGS ##############
CFLAGS = 
CFLAGS += -g
CFLAGS += -Wall 
CFLAGS += -O2
CFLAGS += -mmcu=$(DEVICE)
CFLAGS += -DF_CPU=$(F_CPU)UL
CFLAGS += -I $(INCLUDE_DIR)

######### GCC ASM FLAGS ##############

AFLAGS =
AFLAGS += -DF_CPU=$(F_CPU)UL 
AFLAGS += -x assembler-with-cpp
AFLAGS += -Wall
AFLAGS += -mmcu=$(DEVICE)



#######  LD Script #################
LDFLAGS		?= 
LDFLAGS		+= -Wl,-Map,$(BINARY).map


LD_LIBS  =
#LDLIBS		+= -lopencm3_stm32f1
#LDLIBS		+= -Wl,--start-group -lc -lgcc -lnosys -Wl,--end-group 
#include <math.h>
#LDLIBS          += -lm

	
#.SUFFIXES: .elf .bin .hex .srec .list .map .images
#.SECONDEXPANSION:
#.SECONDARY:

#all: elf lst text eeprom
all:    $(BINARY).elf lst text eeprom

text:   hex 


#text:   hex bin
#eeprom: ehex ebin 

#include $(libopenCM3Path)/ld/Makefile.linker

elf:  $(BINARY).elf
bin:  $(BINARY).bin
hex:  $(BINARY).hex
lst:  $(BINARY).lst


#%.images: %.bin %.hex %.srec %.list %.map
#	@#printf "*** $* images generated ***\n"


%.elf:  $(OBJS) $(HFILES) 
	$(CC) $(CFLAGS) $(LDFLAGS) -o $(BINARY).elf $(OBJS)  $(LDLIBS)

%.o:	%.s
	$(CC) -c -x assembler-with-cpp $(CFLAGS) $(AFLAGS) -o $@ $< 

%.lst: %.elf
	$(OBJDUMP) -h -S $(*).elf > $(*).lst

#%.bin: %.elf
#	$(OBJCOPY) -j .text -j .data -O binary $(*).elf $(*).bin

%.hex: %.elf
	$(OBJCOPY) -j .text -j .data -O ihex $< $@

#%.srec: %.elf
#	@#printf "  OBJCOPY $(*).srec\n"
#	$(OBJCOPY) -Osrec $(*).elf $(*).srec

#%.elf:  $(OBJS) $(HFILES) 
#	@#printf "  LD      $(*).elf\n"
#	$(CC) $(CFLAGS) $(LDFLAGS) -o $(BINARY).elf $(OBJS)  $(LDLIBS)





eeprom: ehex 

ehex: $(BINARY)_eeprom.hex
ebin: $(BINARY)_eeprom.bin

#%_eeprom.bin: %.elf
#        $(OBJCOPY) -j .eeprom --change-section-lma .eeprom=0 -O binary $< $@

%_eeprom.hex: %.elf
	$(OBJCOPY) -j .eeprom --change-section-lma .eeprom=0 -O ihex $< $@




clean:
	$(RM) $(OBJS)
	$(RM) *.o *.d *.elf *.bin *.hex *.srec *.lst *.map
install: 
	avrdude -c pony-stk200 -P /dev/parport0 -p m88p -e -U flash:w:$(BINARY).hex

usbinstall:
	avrdude -c avrisp2 -P usb -p m88p -e -U flash:w:$(BINARY).hex    

tominstall:
	avrdude -c avrisp -P usb -p m88p -e -U flash:w:$(BINARY).hex

arduinoinstall0:
	avrdude -c arduino -P /dev/ttyUSB0 -b 57600 -p m88p -e -U flash:w:$(BINARY).hex

arduino38400install0:
	avrdude -c arduino -P /dev/ttyUSB0 -b 38400 -p m88p -e -U flash:w:$(BINARY).hex

arduino38400install1:
	avrdude -c arduino -P /dev/ttyUSB1 -b 38400 -p m88p -e -U flash:w:$(BINARY).hex

arduinoinstall1:
	avrdude -c arduino -P /dev/ttyUSB1 -b 57600 -p m88p -e -U flash:w:$(BINARY).hex

arduinoinstall2:
	avrdude -c arduino -P /dev/ttyUSB2 -b 57600 -p m88p -e -U flash:w:$(PRG).hex

arduinoinstall3:
	avrdude -c arduino -P /dev/ttyUSB3 -b 57600 -p m88p -e -U flash:w:$(PRG).hex
	
fastarduinoinstall0:
	avrdude -c arduino -P /dev/ttyUSB0 -b 115200 -p m88p -e -U flash:w:$(BINARY).hex	
	
