# Makefile for Canon EOS 5D Mark II (DIGIC 4 / ARM946E-S)
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump
CFLAGS  = -mcpu=arm946e-s -msoft-float -O2 -Wall -Wextra -c

SRC     = edmac_hook_reference.c
OBJ     = edmac_hook_reference.o
BIN     = AUTOEXEC.BIN

all: $(OBJ)

$(OBJ): $(SRC)
	$(CC) $(CFLAGS) -o $(OBJ) $(SRC)

# Emit a raw flat binary from the compiled object
bin: $(OBJ)
	$(OBJCOPY) -O binary $(OBJ) $(BIN)

disasm: $(OBJ)
	$(OBJDUMP) -d $(OBJ)

clean:
	rm -f $(OBJ) $(BIN)

.PHONY: all bin disasm clean
