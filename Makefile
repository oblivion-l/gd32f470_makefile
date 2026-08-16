SHELL := cmd

.DEFAULT_GOAL := all

PROJECT := app
BUILD_ROOT := build
CONFIG ?= debug
BUILD_DIR := $(BUILD_ROOT)/$(CONFIG)
LDSCRIPT := linker/gd32f470zgt6_flash.ld
MAP := $(BUILD_DIR)/$(PROJECT).map
OPENOCD_SCRIPTS := D:/openocd/openocd/scripts
CCACHE_WINGET := $(firstword $(wildcard $(subst \,/,$(USERPROFILE))/AppData/Local/Microsoft/WinGet/Packages/Ccache.Ccache_Microsoft.Winget.Source_8wekyb3d8bbwe/*/ccache.exe))
CCACHE_BIN := $(strip $(shell where ccache 1>NUL 2>NUL && echo ccache))
ifeq ($(CCACHE_BIN),)
CCACHE_BIN := $(CCACHE_WINGET)
endif
CCACHE_PREFIX :=
ifneq ($(CCACHE_BIN),)
CCACHE_PREFIX := "$(CCACHE_BIN)"
endif

CC := $(CCACHE_PREFIX) arm-none-eabi-gcc
AS := $(CCACHE_PREFIX) arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
OBJDUMP := arm-none-eabi-objdump
SIZE := arm-none-eabi-size
OPENOCD := openocd

OPENOCD_INTERFACE := interface/cmsis-dap.cfg
OPENOCD_TARGET := openocd/gd32f470_swd.cfg

MCU := cortex-m4
FPU := fpv4-sp-d16
FLOATABI := hard
CPU_FLAGS := -mcpu=$(MCU) -mthumb -mfpu=$(FPU) -mfloat-abi=$(FLOATABI)

C_DEFS := -DGD32F470 -DUSE_STDPERIPH_DRIVER

C_INCLUDES := -Iinc \
              -Iapp \
              -IFirmware/CMSIS \
              -IFirmware/CMSIS/GD/GD32F4xx/Include \
              -IFirmware/GD32F4xx_standard_peripheral/Include

CPPFLAGS := $(C_DEFS) $(C_INCLUDES)
WARN_FLAGS := -Wall -Wextra
WARN_FLAGS_VENDOR := -w
COMMON_FLAGS := $(CPU_FLAGS) -ffunction-sections -fdata-sections -fno-common
DEPFLAGS := -MMD -MP
SIZEFLAGS := --format=berkeley

ifeq ($(CONFIG),debug)
OPT_FLAGS := -Og -g3
else ifeq ($(CONFIG),release)
OPT_FLAGS := -O2 -g0 -DNDEBUG
else
$(error Unsupported CONFIG='$(CONFIG)'. Use CONFIG=debug or CONFIG=release)
endif

CFLAGS := $(COMMON_FLAGS) $(OPT_FLAGS) $(WARN_FLAGS) $(DEPFLAGS)
CFLAGS_VENDOR := $(COMMON_FLAGS) $(OPT_FLAGS) $(WARN_FLAGS_VENDOR) $(DEPFLAGS)
ASFLAGS := $(CPU_FLAGS) $(CPPFLAGS) -x assembler-with-cpp $(DEPFLAGS)

LDFLAGS := $(CPU_FLAGS) \
           -T$(LDSCRIPT) \
           -Wl,--gc-sections \
           -Wl,-Map=$(MAP) \
           -Wl,--print-memory-usage \
           -nostartfiles \
           --specs=nano.specs \
           --specs=nosys.specs

LDLIBS := -lm

rwildcard = $(foreach d,$(wildcard $1*),$(call rwildcard,$d/,$2) $(filter $(subst *,%,$2),$d))

SRC_APP_DIRS := src app
SRC_APP := $(foreach dir,$(SRC_APP_DIRS),$(call rwildcard,$(dir)/,*.c))

SRC_CMSIS := \
	Firmware/CMSIS/GD/GD32F4xx/Source/system_gd32f4xx.c

SRC_STD := $(wildcard Firmware/GD32F4xx_standard_peripheral/Source/*.c)

SRC_C := $(SRC_APP) $(SRC_CMSIS) $(SRC_STD)
SRC_S := startup/startup_gd32f470zgt6.s

OBJ_C := $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRC_C))
OBJ_S := $(patsubst %.s,$(BUILD_DIR)/%.o,$(SRC_S))
OBJS := $(OBJ_C) $(OBJ_S)
DEPS := $(OBJS:.o=.d)

ELF := $(BUILD_DIR)/$(PROJECT).elf
HEX := $(BUILD_DIR)/$(PROJECT).hex
BIN := $(BUILD_DIR)/$(PROJECT).bin
LIST := $(BUILD_DIR)/$(PROJECT).list

.PHONY: all clean flash print debug release size rebuild list

all: $(ELF) $(HEX) $(BIN)

debug:
	@$(MAKE) CONFIG=debug

release:
	@$(MAKE) CONFIG=release

rebuild:
	@$(MAKE) clean
	@$(MAKE) all

print:
	@echo SHELL=$(SHELL)
	@echo CONFIG=$(CONFIG)
	@echo BUILD_DIR=$(BUILD_DIR)
	@echo CCACHE_BIN=$(CCACHE_BIN)
	@echo CC=$(CC)
	@echo CPPFLAGS=$(CPPFLAGS)
	@echo CFLAGS=$(CFLAGS)
	@echo ASFLAGS=$(ASFLAGS)
	@echo LDFLAGS=$(LDFLAGS)
	@echo LDLIBS=$(LDLIBS)
	@echo LDSCRIPT=$(LDSCRIPT)
	@echo MAP=$(MAP)
	@echo ELF=$(ELF)
	@echo SRC_APP=$(SRC_APP)
	@echo SRC_STD=$(SRC_STD)
	@echo SRC_S=$(SRC_S)

$(ELF): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) $(LDLIBS) -o $@
	$(SIZE) $(SIZEFLAGS) $@

$(HEX): $(ELF)
	$(OBJCOPY) -O ihex $< $@

$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

$(LIST): $(ELF)
	$(OBJDUMP) -h -S $< > $@

list: $(LIST)

size: $(ELF)
	$(SIZE) $(SIZEFLAGS) $<

$(BUILD_DIR)/Firmware/%.o: Firmware/%.c
	@if not exist "$(@D)" mkdir "$(@D)" 2>NUL || rem
	$(CC) -c $(CPPFLAGS) $(CFLAGS_VENDOR) $< -o $@

$(BUILD_DIR)/%.o: %.c
	@if not exist "$(@D)" mkdir "$(@D)" 2>NUL || rem
	$(CC) -c $(CPPFLAGS) $(CFLAGS) $< -o $@

$(BUILD_DIR)/%.o: %.s
	@if not exist "$(@D)" mkdir "$(@D)" 2>NUL || rem
	$(AS) -c $(ASFLAGS) $< -o $@

flash: $(ELF)
	$(OPENOCD) -s "$(OPENOCD_SCRIPTS)" -f $(OPENOCD_INTERFACE) -f $(OPENOCD_TARGET) -c "transport select swd" -c "adapter speed 1000" -c "init" -c "reset halt" -c "flash write_image erase $(ELF)" -c "verify_image $(ELF)" -c "mww 0xE000ED0C 0x05FA0004" -c "shutdown"

clean:
	@echo Cleaning $(BUILD_ROOT)...
	@if exist "$(BUILD_ROOT)" rmdir /S /Q "$(BUILD_ROOT)"

-include $(DEPS)
