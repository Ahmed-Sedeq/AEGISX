# AEGIS X Firmware (Microchip Studio / AVR-GCC)

- **Device:** `ATmega32A`
- **Clock:** `16 MHz` external crystal (`F_CPU = 16000000UL`)
- **Include Path Required:** In Microchip Studio, go to **Project Properties → Toolchain → AVR/GNU C Compiler → Directories** and add `../include` (or `include` relative to the `.cproj` file).
- **Source Files:** Add all `.c` files under `src/app/`, `src/comm/`, and `src/drivers/` to Solution Explorer.
- **Building Both Nodes:**
  1. Set `#define NODE_ID 1` in `include/project_config.h`, press `F7`, copy `Debug/*.hex` to `build/Node01.hex`.
  2. Set `#define NODE_ID 2` in `include/project_config.h`, press `F7`, copy `Debug/*.hex` to `build/Node02.hex`.
- **Standalone Motor Test (No Modbus Master):** Set `#define APP_DEMO_MODE 1` in `include/project_config.h`.
