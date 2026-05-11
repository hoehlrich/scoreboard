# Scoreboard firmware

STM32F401RE Nucleo board, bare-metal HAL

## One-time setup: copy two files from STM32CubeF4

The HAL tree at provides everything except a board-specific startup file and
linker script. Grab them from the UART_Printf example and put them in the
project root

```
STM32F401RETX_FLASH.ld
startup_stm32f401retx.s
```

## Build and flash

```
make
make flash
make clean
```

