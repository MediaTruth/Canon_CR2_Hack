# Makefile for Canon EOS 5D Mark II (DIGIC 4 / ARM946E-S), 5D Mark III reference object
CC      = arm-none-eabi-gcc
OBJDUMP = arm-none-eabi-objdump
CFLAGS  = -mcpu=arm946e-s -msoft-float -O2 -Wall -Wextra -c

TARGET  = edmac_hook_reference.o
SRC     = edmac_hook_reference.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

disasm: $(TARGET)
	$(OBJDUMP) -d $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all disasm clean
