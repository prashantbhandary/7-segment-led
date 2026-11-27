# 7-Segment LED Display

[![DOI](https://img.shields.io/badge/DOI-10.13140%2FRG.2.2.18100.28808-blue)](https://doi.org/10.13140/RG.2.2.18100.28808)

A 4-digit multiplexed 7-segment LED display PCB designed in KiCad.

## Paper
This project is described in a technical report:
**A Large 4-Digit Seven-Segment Display from 60 Discrete SMD LEDs, Multiplexed by an ESP32: Design Note** — **Prashant Bhandari**, 2026. [Read the paper](https://www.researchgate.net/publication/418425723) · DOI: [10.13140/RG.2.2.18100.28808](https://doi.org/10.13140/RG.2.2.18100.28808)

## Preview

| Schematic | PCB Layout | 3D View |
|-----------|------------|---------|
| ![Schematic](images/sck.png) | ![PCB](images/pcb.png) | ![3D](images/3d.png) |

## How It Works

4 digits are driven via multiplexing — each digit's common cathode is switched by a BC847 NPN transistor. Segment lines are shared across all digits with 220Ω current-limiting resistors.

## Bill of Materials

| Component | Qty | Part |
|-----------|-----|------|
| LEDs (0805) | 60 | LS R976-NR-1 |
| NPN Transistors | 4 | BC847 (SOT-23) |
| Resistors 220Ω (0805) | 8 | RS-05K2200FT |
| Resistors 1KΩ (0805) | 4 | KTR10EZPF1001 |
| Pin Headers | 3 | 10-pin, 4-pin, 2-pin (2.54mm) |

## Connectors

| Connector | Pins | Function |
|-----------|------|----------|
| J1 | 10 | Segment lines (SEG_A–H + VCC + GND) |
| J3 | 4 | Digit select (DIG_0–3) |
| J2 | 2 | Power |

## Files

- `*.kicad_sch` — schematic
- `*.kicad_pcb` — PCB layout
- `fb1/` — Gerber files for fabrication
- `bom/ibom.html` — interactive BOM (open in browser)
- `7-segment-led.csv` — component list

## Tools

- [KiCad](https://www.kicad.org/) 7+
