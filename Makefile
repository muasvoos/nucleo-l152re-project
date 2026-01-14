# Makefile for Nucleo-L152RE Project

# Project name
PROJECT = nucleo-l152re

# Toolchain
CC = arm-none-eabi-gcc
AS = arm-none-eabi-gcc
LD = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump
SIZE = arm-none-eabi-size

# Directories
SRC_DIR = src
INC_DIR = inc
STARTUP_DIR = startup
BUILD_DIR = build

# Source files
C_SOURCES = $(wildcard $(SRC_DIR)/*.c)
ASM_SOURCES = $(wildcard $(STARTUP_DIR)/*.s)

# Object files
OBJECTS = $(addprefix $(BUILD_DIR)/,$(notdir $(C_SOURCES:.c=.o)))
OBJECTS += $(addprefix $(BUILD_DIR)/,$(notdir $(ASM_SOURCES:.s=.o)))

# Linker script
LDSCRIPT = STM32L152RETx.ld

# MCU flags
MCU = -mcpu=cortex-m3 -mthumb

# Compiler flags
CFLAGS = $(MCU)
CFLAGS += -Wall -Wextra
CFLAGS += -fdata-sections -ffunction-sections
CFLAGS += -I$(INC_DIR)
CFLAGS += -g -O0

# Assembler flags
ASFLAGS = $(MCU)
ASFLAGS += -g

# Linker flags
LDFLAGS = $(MCU)
LDFLAGS += -T$(LDSCRIPT)
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -Wl,-Map=$(BUILD_DIR)/$(PROJECT).map
LDFLAGS += --specs=nosys.specs
LDFLAGS += -nostartfiles

# Default target
all: $(BUILD_DIR)/$(PROJECT).elf $(BUILD_DIR)/$(PROJECT).hex $(BUILD_DIR)/$(PROJECT).bin size

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Compile C files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Assemble ASM files
$(BUILD_DIR)/%.o: $(STARTUP_DIR)/%.s | $(BUILD_DIR)
	$(AS) $(ASFLAGS) -c $< -o $@

# Link
$(BUILD_DIR)/$(PROJECT).elf: $(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) -o $@

# Create HEX file
$(BUILD_DIR)/$(PROJECT).hex: $(BUILD_DIR)/$(PROJECT).elf
	$(OBJCOPY) -O ihex $< $@

# Create BIN file
$(BUILD_DIR)/$(PROJECT).bin: $(BUILD_DIR)/$(PROJECT).elf
	$(OBJCOPY) -O binary $< $@

# Display size
size: $(BUILD_DIR)/$(PROJECT).elf
	$(SIZE) $<

# Flash using st-flash
flash: $(BUILD_DIR)/$(PROJECT).bin
	st-flash write $< 0x08000000

# Flash using OpenOCD
flash-openocd: $(BUILD_DIR)/$(PROJECT).elf
	openocd -f interface/stlink.cfg -f target/stm32l1.cfg -c "program $< verify reset exit"

# Erase flash
erase:
	st-flash erase

# Clean build files
clean:
	rm -rf $(BUILD_DIR)

# Debug with OpenOCD (start GDB server)
debug-server:
	openocd -f interface/stlink.cfg -f target/stm32l1.cfg

# Disassemble
disasm: $(BUILD_DIR)/$(PROJECT).elf
	$(OBJDUMP) -d $< > $(BUILD_DIR)/$(PROJECT).dis

.PHONY: all clean flash flash-openocd erase size debug-server disasm
