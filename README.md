# Traffic Light Management - RL78 R7F100GAJ

This project is configured for Renesas **RL78/R7F100GAJ** and **CS+ V8.13**
with the Smart Configurator.

The current `main()` is a one-lamp hardware test: it blinks lamp 1 on P0.0 once
per second. The other traffic-control and RS-485 routines remain in `main.c`,
but are not started by this test entry point.

## Build

The generated Smart Configurator sources are included in `src\smc_gen`. Open
`uart_spi_integrated.mtpj` in CS+ and run **Project > Clean**, then **Project >
Rebuild**.

If you change peripheral or pin settings, regenerate the code from
`uart_spi_integrated.scfg` in Smart Configurator and include the updated
`src\smc_gen` files.

## Build warnings

The CC-RL optimization setting has been changed from `-Odefault` to `-Olite`
to avoid warning `W0511187` on compiler evaluations whose `-Odefault` license
period has expired.

If CS+ reports a missing file under `src\smc_gen`, verify that the folder is
beside `uart_spi_integrated.mtpj` and that the project was opened from its
repository directory.

Connect P0.0 to an appropriate current-limited LED or external lamp driver;
do not connect a traffic lamp directly to the MCU pin.
