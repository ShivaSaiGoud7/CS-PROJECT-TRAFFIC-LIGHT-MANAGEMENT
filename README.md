# Traffic Light Management - RL78 R7F100GAJ

This project is configured for Renesas **RL78/R7F100GAJ** and **CS+ V8.13**
with the Smart Configurator.

## Required setup

The repository does not contain generated `src\smc_gen` files. Before building,
open `uart_spi_integrated.mtpj` in CS+, open the Smart Configurator, and generate
code.

The generated project must contain:

```text
src\smc_gen\Config_CSI11\
src\smc_gen\Config_PORT\
src\smc_gen\Config_UART2\
src\smc_gen\general\
src\smc_gen\r_bsp\
src\smc_gen\r_config\
src\smc_gen\r_pincfg\
```

Then select **Project > Clean** and **Project > Rebuild**.

## Build warnings

The CC-RL optimization setting has been changed from `-Odefault` to `-Olite`
to avoid warning `W0511187` on compiler evaluations whose `-Odefault` license
period has expired.

If an error still reports an input file under `src\smc_gen` as missing, the
Smart Configurator code has not been generated or was generated into another
project folder. Reopen `uart_spi_integrated.scfg` and regenerate code into this
project.
