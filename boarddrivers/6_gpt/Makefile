CROSS_COMPILE	:= arm-linux-gnueabihf-
TARGET			:= 6_gpt

CC				:= $(CROSS_COMPILE)gcc
LD				:= $(CROSS_COMPILE)ld
OBJCOPY			:= $(CROSS_COMPILE)objcopy
OBJDUMP			:= $(CROSS_COMPILE)objdump

INCDIRS			:=  projects \
					bsd/clk \
					bsd/gpio \
					bsd/led \
					bsd/it \
					bsd/gpt \
					bsd/epit \
					system/systick \
					system/delay \
					imx6ull

SRCDIRS			:=  projects \
					bsd/clk \
					bsd/gpio \
					bsd/led \
					bsd/it \
					bsd/gpt \
					bsd/epit \
					system/systick \
					system/delay \
					imx6ull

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
	$(LD) -Timx6u.lds -o $(TARGET).elf $^
	$(OBJCOPY) -O binary -S $(TARGET).elf $@
	$(OBJDUMP) -D -m arm $(TARGET).elf > $(TARGET).dis

$(SOBJS) : objs/%.o : %.S
	$(CC) -Wall -nostdlib -marm $(INCLUDE) -c -O2 -o $@ $<

$(COBJS) : objs/%.o : %.c
	$(CC) -Wall -nostdlib -marm $(INCLUDE) -c -O2 -o $@ $<

.PHONY : clean
.PHONY : print

clean:
	rm -rf $(TARGET).elf $(TARGET).bin $(TARGET).dis $(OBJS)

print:
	@echo "INCLUDE = $(INCLUDE)"
	@echo "SFILES = $(SFILES)"
	@echo "CFILES = $(CFILES)"
	@echo "SFILESNODIR = $(SFILESNODIR)"
	@echo "CFILESNODIR = $(CFILESNODIR)"
	@echo "OBJS = $(OBJS)"
	@echo "SOBJS = $(SOBJS)"
	@echo "COBJS = $(COBJS)"