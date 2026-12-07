# AgroNova — IoT-Based Smart Greenhouse Monitoring and Control System

**Team #8 · Section 58 · School of Computing Science and Engineering, Galgotias University**
- Abhinav Pal (`23SCSE1011615`)
- Aman Raj Parashar (`23SCSE1012657`)
- Himanshi Chaudhary (`23SCSE1011840`)
- **Guide:** Dr. S. Premkumar

## Contents
- `index.html` — Minimal interactive Smart Greenhouse web dashboard (open directly in any browser or enable GitHub Pages).
- `Greenhouse/control.h` — Hysteresis controller logic in C++.
- `Greenhouse/AgroNova_ESP32.ino` — ESP32 / Arduino hardware sketch.
- `test.cpp` — 17-step verification suite (`g++ -std=c++11 test.cpp -o check && ./check`).

## Switching Thresholds
| Output | Switch ON | Switch OFF |
| :--- | :--- | :--- |
| Water Pump | Soil ≤ 30% | Soil ≥ 45% |
| Ventilation Fan | Temp ≥ 30 °C or RH ≥ 80% | Temp ≤ 27 °C and RH ≤ 70% |
| Grow Light | Light ≤ 25% | Light ≥ 40% |
