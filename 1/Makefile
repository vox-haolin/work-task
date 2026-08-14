
TARGET = bootloader
CC = arm-none-eabi-gcc
LDSCRIPT = step2-bootloader.ld
CFLAGS = -mcpu=cortex-m3 -mthumb -00 -g -nostdlib
LDFLAGS = -T$(LDSCRIPT) -nostdlib -Wl,--gc-sections
$(TARGET).elf : main.o startup.o
$(CC) $(LDFLAGS) -o $@ $^ %.o: %.c
$(CC) $(CFLAGS) -c -o $@ $<
clean:
	rm -f *.o *.elf
