# Project name
TARGET = scoreboard

# Toolchain
PREFIX  = arm-none-eabi-
CC      = $(PREFIX)gcc
OBJCOPY = $(PREFIX)objcopy
SIZE    = $(PREFIX)size

# Paths
CUBE     = $(HOME)/.local/share/stm32cube/STM32CubeF4
HAL_DIR  = $(CUBE)/Drivers/STM32F4xx_HAL_Driver
CMSIS    = $(CUBE)/Drivers/CMSIS

BUILD_DIR = build

# MCU flags
MCU = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

# Defines
DEFINES = -DSTM32F401xE -DUSE_HAL_DRIVER

# Includes
INCLUDES = \
  -Iinc \
  -I$(HAL_DIR)/Inc \
  -I$(HAL_DIR)/Inc/Legacy \
  -I$(CMSIS)/Device/ST/STM32F4xx/Include \
  -I$(CMSIS)/Include

# Compiler flags
CFLAGS = $(MCU) $(DEFINES) $(INCLUDES) -Wall -Wextra -O2 -g3 \
         -ffunction-sections -fdata-sections -std=gnu11 \
         -MMD -MP -MF"$(@:%.o=%.d)"

# Linker flags
LDSCRIPT = STM32F401RETX_FLASH.ld
LDFLAGS  = $(MCU) -T$(LDSCRIPT) -Wl,--gc-sections -Wl,-Map=$(BUILD_DIR)/$(TARGET).map \
           --specs=nano.specs -lc -lm -lnosys

# Sources -- your code
APP_SRCS = $(wildcard src/*.c)

# Sources -- HAL (only what we use; add more as needed)
HAL_SRCS = \
  $(HAL_DIR)/Src/stm32f4xx_hal.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_cortex.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_rcc.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_rcc_ex.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_gpio.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_dma.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_dma_ex.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_spi.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_pwr.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_pwr_ex.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_flash.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_flash_ex.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_flash_ramfunc.c \
  $(HAL_DIR)/Src/stm32f4xx_hal_exti.c

# CMSIS system file
SYS_SRC = $(CMSIS)/Device/ST/STM32F4xx/Source/Templates/system_stm32f4xx.c

# Startup
ASM_SRCS = startup_stm32f401retx.s

CSRCS = $(APP_SRCS) $(HAL_SRCS) $(SYS_SRC)

# Objects (mirror source dir layout in build/)
OBJS  = $(addprefix $(BUILD_DIR)/, $(notdir $(CSRCS:.c=.o)))
OBJS += $(addprefix $(BUILD_DIR)/, $(ASM_SRCS:.s=.o))

# vpath so make can find .c sources without echoing full paths
vpath %.c $(sort $(dir $(CSRCS))) $(HAL_DIR)/Src $(dir $(SYS_SRC))
vpath %.s .

.PHONY: all clean flash size

all: $(BUILD_DIR)/$(TARGET).bin size

$(BUILD_DIR):
	mkdir -p $@

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.s | $(BUILD_DIR)
	$(CC) $(MCU) -c $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

size: $(BUILD_DIR)/$(TARGET).elf
	$(SIZE) $<

flash: $(BUILD_DIR)/$(TARGET).bin
	st-flash write $< 0x8000000

clean:
	rm -rf $(BUILD_DIR)

-include $(OBJS:.o=.d)
