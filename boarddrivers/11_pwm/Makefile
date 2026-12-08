CROSS_COMPILE	:= arm-linux-gnueabihf-
TARGET			:= pwm
CC				:= $(CROSS_COMPILE)gcc
LD				:= $(CROSS_COMPILE)ld
OBJCOPY			:= $(CROSS_COMPILE)objcopy
OBJDUMP			:= $(CROSS_COMPILE)objdump

LIBPATH := -lgcc -L /usr/lib/gcc-cross/arm-linux-gnueabihf/15

INCDIRS			:=  projects \
					bsp/clk \
					bsp/gpio \
					bsp/led \
					bsp/it \
					bsp/gpt \
					bsp/epit \
					bsp/uart \
					bsp/lcdrgb \
					bsp/i2c \
					bsp/spi \
					bsp/ICM20608 \
					bsp/AP3216C \
					bsp/pwm \
					system/systick \
					system/delay \
					imx6ull \
					stdio/include

SRCDIRS			:=  projects \
					bsp/clk \
					bsp/gpio \
					bsp/led \
					bsp/it \
					bsp/gpt \
					bsp/epit \
					bsp/uart \
					bsp/lcdrgb \
					bsp/i2c \
					bsp/spi \
					bsp/AP3216C \
					bsp/ICM20608 \
					bsp/pwm \
					system/systick \
					system/delay \
					imx6ull \
					stdio/lib

INCLUDE			:= $(patsubst %, -I %,$(INCDIRS))

SFILES			:= $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.S))
CFILES			:= $(foreach dir, $(SRCDIRS), $(wildcard $(dir)/*.c))

SFILESNODIR		:= $(notdir $(SFILES))
CFILESNODIR		:= $(notdir $(CFILES))

SOBJSNODIR		:= $(SFILESNODIR:.S=.o)
COBJSNODIR		:= $(CFILESNODIR:.c=.o)

SOBJS			:= $(addprefix objs/, $(SOBJSNODIR))
COBJS			:= $(addprefix objs/, $(COBJSNODIR))

OBJS			:= $(SOBJS) $(COBJS)

VPATH			:= $(SRCDIRS)

$(TARGET).bin : $(OBJS)
	$(LD) -Timx6u.lds --no-warn-rwx-segments -o $(TARGET).elf $^ $(LIBPATH)
	$(OBJCOPY) -O binary -S $(TARGET).elf $@
	$(OBJDUMP) -D -m arm $(TARGET).elf > $(TARGET).dis

$(SOBJS) : objs/%.o : %.S
	$(CC) -Wall -nostdlib -marm $(INCLUDE) -c -O2 -o $@ $<

$(COBJS) : objs/%.o : %.c
	$(CC) -Wall -nostdlib -fno-builtin -fno-tree-loop-distribute-patterns -Wno-builtin-declaration-mismatch -marm $(INCLUDE) -c -O2 -o $@ $<

.PHONY : clean
.PHONY : print
.PHONY : check

clean:
	rm -rf $(TARGET).elf $(TARGET).bin $(TARGET).dis $(OBJS)

check:
	ls -l /dev/disk/by-id/ | grep -v part
	
print:
	@echo "INCLUDE = $(INCLUDE)"
	@echo "SFILES = $(SFILES)"
	@echo "CFILES = $(CFILES)"
	@echo "SFILESNODIR = $(SFILESNODIR)"
	@echo "CFILESNODIR = $(CFILESNODIR)"
	@echo "OBJS = $(OBJS)"
	@echo "SOBJS = $(SOBJS)"
	@echo "COBJS = $(COBJS)"