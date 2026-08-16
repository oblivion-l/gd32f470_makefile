# GD32F470ZGT6 Makefile Project

GCC/Make based GD32F470ZGT6 project for local development with:

- `arm-none-eabi-gcc`
- `make`
- `ccache`
- `openocd`
- VS Code `cortex-debug`

Current board defaults:

- LED: `PD7`
- UART log: `USART0` on `PA9/PA10`
- External crystal: `25 MHz`
- OpenOCD target: `openocd/gd32f470_swd.cfg` (custom, avoids STM32 DBGMCU writes)

Project layout:

- `src/main.c`: application entry. Board init then a cooperative super-loop;
  business logic is written here directly.
- `src/board.c`: board bring-up and startup banner
- `src/bsp_led.c` / `src/bsp_usart.c`: board-level drivers
- `src/systick.c`: millisecond tick and delay
- `src/syscalls.c` / `src/sysmem.c`: newlib retarget
- `src/gd32f4xx_it.c`: interrupt handlers
- `app/`: application drivers (`bsp_basic_timer`, `bsp_key`), each `.c`/`.h` kept together
- `Firmware/`: GD32F4xx standard peripheral library + CMSIS
- `startup/`, `linker/`: chip startup and linker script

Recommended workflow:

- Write feature code in `src/main.c`; add new drivers as `app/xxx.c` + `app/xxx.h`
- The Makefile auto-globs `Firmware/GD32F4xx_standard_peripheral/Source/*.c`, and
  `Firmware/CMSIS/GD/GD32F4xx/Include/gd32f4xx_libopt.h` enables all peripheral headers,
  so adding a peripheral requires no build-config edit
- Keep chip startup, linker, and `Firmware/` untouched unless you are intentionally changing the platform
- Use `make -j CONFIG=debug` for normal development
- Use `make flash CONFIG=debug` to program the board
