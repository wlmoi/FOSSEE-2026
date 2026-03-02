# Smart Energy Audit Node (Solo) — Wokwi Proof

This is a **single-participant**, judge-friendly proof project for FOSSEE OSHW Hackathon 2026.

## Theme
Energy & Sustainability

## Core Build
ESP32 + simulated voltage/current/power-factor sensing + alert + local logging dashboard (Serial Monitor)

## Files
- `sketch.ino`: firmware
- `src/main.cpp`: PlatformIO entrypoint that includes `sketch.ino`
- `diagram.json`: Wokwi circuit
- `wokwi.toml`: Wokwi CI/local runner config
- `platformio.ini`: build config to generate firmware/elf for Wokwi VS Code

## What this proves
- Real-time V, I, PF, Power (W)
- Accumulated Energy (Wh)
- Estimated electricity cost (INR)
- High-load alert (`HIGH_LOAD`) + red LED trigger
- Structured CSV logs every 5 seconds for report evidence

LED path is wired as indicator-only: `GPIO2 -> LED(A) -> LED(C) -> 220Ω resistor -> GND`.
Note: if `LED:A` is connected directly to GND, the LED will not forward-bias and will not light.

## Run in Wokwi
1. Open https://wokwi.com/ and create a new ESP32 project.
2. Replace default `sketch.ino` with this project’s `sketch.ino`.
3. Replace default `diagram.json` with this project’s `diagram.json`.
4. Start simulation and open Serial Monitor.
5. Move three potentiometers:
   - `potV` controls voltage (mapped to ~180V to 260V)
   - `potI` controls current (mapped to ~0A to 15A)
   - `potPF` controls power factor (mapped to ~0.55 to 1.00)

For browser use, `sketch.ino` + `diagram.json` are sufficient.

For Wokwi VS Code extension:
1. Run build once: `pio run`
2. This generates:
   - `build/firmware.bin`
   - `build/firmware.elf`
3. Start Wokwi simulation again.

If `pio` is not installed, install PlatformIO Core or use the browser simulator first.

## If Wokwi Terminal shows no output
1. Stop simulation, then start it again after build completes.
2. Confirm `build/firmware.bin` and `build/firmware.elf` exist.
3. Ensure monitor baud is `115200`.
4. Look for startup lines: `STATUS: boot_ok` and periodic `STATUS: running`.

## Demo Script (2 minutes)
1. Show baseline load (low current) and stable metrics.
2. Increase `potI` and `potV` to simulate high consumption.
3. Show `HIGH_LOAD` alert and red LED on GPIO2.
4. Keep running for ~1 minute and show energy/cost growth.
5. Export/copy Serial CSV logs for report charts.

## Calibration Note (for physical prototype)
In real hardware, replace pots with voltage/current sensors and calibrate against a reference meter:
- Record 5 load points
- Fit linear correction (gain + offset)
- Publish calibration table and residual error in report

## Open-Source Packaging Checklist
- Include schematic and BOM
- Publish firmware source
- Add replication steps
- Add license and attributions for reused assets
