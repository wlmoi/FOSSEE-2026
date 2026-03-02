# Proof of Work Checklist (Wokwi)

Use this to prove your Smart Energy Audit Node works before submission.

## A) Simulation Evidence
- [ ] Simulation starts successfully in Wokwi
- [ ] Serial Monitor shows CSV header
- [ ] Voltage, current, and PF values change when potentiometers are moved
- [ ] `power_w` responds consistently to V/I/PF changes
- [ ] `energy_wh` increases over time
- [ ] `cost_inr` increases over time
- [ ] Alert turns `HIGH_LOAD` when power exceeds threshold
- [ ] LED turns ON during high-load condition

## B) Data Evidence to Save
Collect at least 3 screenshots and 1 CSV log:
1. Baseline state (normal load)
2. High-load state with alert + LED
3. Energy/cost accumulation after 60–120s run
4. Copy Serial output into `sample-log.csv`

## C) Report Claims You Can Safely Make
- The prototype performs real-time energy estimation from sensor inputs.
- The node provides threshold alerting for high-load scenarios.
- The system logs structured data suitable for energy audit analysis.

Do not claim certified billing accuracy unless validated on real hardware with reference instrumentation.

## D) Judge-Ready 30-Second Summary
"This ESP32-based open-source node estimates voltage, current, power factor, power, and cumulative energy in real-time. It issues high-load alerts and logs CSV data for audit evidence. The Wokwi simulation demonstrates behavior under variable load conditions, and the same firmware architecture is ready for physical sensors with calibration."
