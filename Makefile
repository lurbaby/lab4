TARGET = lab4
CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size

CFLAGS = -mcpu=cortex-m4 -mthumb -O0 -g -Wall
LDFLAGS = -T STM32F411CEUx_FLASH.ld -nostartfiles -Wl,--gc-sections

SRCS = main.c startup.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET).bin size

$(TARGET).elf: $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

size: $(TARGET).elf
	$(SIZE) $<

clean:
	rm -f *.o *.elf *.bin

flash: $(TARGET).bin
	dfu-util -d 0483:df11 -a 0 -s 0x08000000:leave -D $(TARGET).bin
