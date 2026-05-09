# Driver Fatigue Detection and Alert System — LPC1768

> A real-time embedded driver monitoring system using the NXP LPC1768 ARM Cortex-M3 microcontroller. Detects steering inactivity via ADC and triggers an audible buzzer alert — implemented entirely using onboard peripherals, Embedded C, Keil µVision5, and Flash Magic.

---

## Table of Contents

- [Overview](#overview)
- [Problem Statement](#problem-statement)
- [System Design](#system-design)
- [Hardware](#hardware)
- [Firmware](#firmware)
- [Tools Used](#tools-used)
- [How to Build and Flash](#how-to-build-and-flash)
- [Results](#results)
- [Applications](#applications)
- [Key Learnings](#key-learnings)

---

## Overview

This project implements a low-cost driver fatigue detection system on the **NXP LPC1768 ARM Cortex-M3** microcontroller. A potentiometer simulates steering wheel activity — its analog output is continuously sampled by the LPC1768's onboard 12-bit ADC. If the ADC value drops below a configured threshold (indicating steering inactivity), the system immediately activates an onboard piezoelectric buzzer as a fatigue alert.

No external ICs, driver circuits, or display modules are used. The entire system runs on the LPC1768 trainer board's onboard peripherals.

---

## Problem Statement

Driver fatigue is a leading cause of road accidents, especially for long-haul truck drivers, night-shift commuters, and highway travellers. Conventional vehicles lack embedded mechanisms to detect inattentiveness in real time.

This project addresses that gap by building a lightweight, register-level embedded system that:
- Continuously monitors steering activity via ADC
- Triggers an immediate audible alert on fatigue detection
- Operates in real time with a response latency of ≤ 200 ms

---

## System Design

### Block Diagram

```
┌─────────────────────────────────────────────────────────┐
│                                                         │
│  [Potentiometer]  →  P0.24 (AD0.1)  →  [LPC1768 ADC]  │
│                                              │           │
│                                    Threshold Comparison  │
│                                    (ADC < 2000 ?)        │
│                                              │           │
│                                        P2.0 (GPIO)       │
│                                              │           │
│                                         [Buzzer]         │
│                                    (Active HIGH alert)   │
└─────────────────────────────────────────────────────────┘
```

### Threshold Logic

| Condition            | ADC Value | Buzzer | Driver Status    |
|----------------------|-----------|--------|------------------|
| Normal (active)      | > 2000    | OFF    | Driver Active    |
| Fatigue (inactive)   | < 2000    | ON     | Fatigue Detected |
| Boundary             | ≈ 2000    | Transitions | Boundary    |

### ADC Pin Mapping

| Signal                | LPC1768 Pin     | Function                        |
|-----------------------|-----------------|---------------------------------|
| Potentiometer Wiper   | P0.24 (AD0.1)   | Analog input — steering sim     |
| Buzzer Control        | P2.0 (GPIO)     | Alert output — active HIGH      |

---

## Hardware

All components are onboard the LPC1768 trainer board — no external wiring needed.

| Component            | Specification                                        | Role                     |
|----------------------|------------------------------------------------------|--------------------------|
| NXP LPC1768 MCU      | ARM Cortex-M3, 100 MHz, 512 KB Flash, 12-bit ADC    | Central processing unit  |
| Potentiometer        | Wiper → P0.24 (AD0.1), 0–3.3 V output              | Steering wheel simulation|
| Buzzer               | Connected to P2.0, Active HIGH, direct GPIO drive   | Fatigue audible alert    |
| LPC1768 Trainer Board| Embedded dev board with onboard peripherals          | Hardware platform        |
| USB Cable (Type-B)   | Board power + Flash Magic connection                 | Power and programming    |

---


### Firmware Flow

```
System Init (ADC + GPIO)
        │
        ▼
  ┌─────────────┐
  │  ADC Read   │  ← Polls every 200 ms
  └──────┬──────┘
         │
    ADC < 2000?
    ┌────┴────┐
   YES       NO
    │         │
 Buzzer ON  Buzzer OFF
    └────┬────┘
         │
      (repeat)
```

---

## Tools Used

| Tool                    | Purpose                                                   |
|-------------------------|-----------------------------------------------------------|
| Keil µVision5 (MDK-ARM) | Embedded C IDE — ARM Compiler 5, Cortex-M3 target        |
| Flash Magic (v13+)      | UART ISP flashing — Device: LPC1768, Baud: 9600, OSC: 12 MHz |
| Embedded C              | Firmware language — register-level peripheral programming |

---

## How to Build and Flash

### 1. Build in Keil µVision5

1. Open the project in Keil µVision5.
2. Set the target device to **LPC1768** with the LPC1700 DFP device pack.
3. Build the project (`F7`) — this generates the `.hex` file in the output folder.

### 2. Flash using Flash Magic

1. Hold the **ISP/BOOT pin LOW** and reset the LPC1768 to enter bootloader mode.
2. Open Flash Magic and configure:
   - **Device:** LPC1768
   - **Interface:** None (ISP)
   - **Oscillator:** 12 MHz
   - **Baud Rate:** 9600
   - **COM Port:** Your USB COM port
3. Load the generated `.hex` file.
4. Tick **"Erase blocks used by Hex File"**.
5. Click **Start** — flashing completes in under 15 seconds.
6. Release the ISP pin and reset — the application starts immediately.

---

## Results

The system was successfully validated on the LPC1768 trainer board across all operating conditions.

| Potentiometer Position | ADC Value | Buzzer Status | Driver Condition |
|------------------------|-----------|---------------|------------------|
| High Rotation          | > 2000    | OFF           | Driver Active    |
| Low Rotation           | < 2000    | ON            | Fatigue Detected |
| Mid-point (Boundary)   | ≈ 2000    | Transitions   | Boundary         |

- **Response latency:** ≤ 200 ms (one ADC sample cycle)
- **Alert behaviour:** Level-triggered — buzzer stays ON until steering activity is restored
- **False triggers:** None observed during sustained normal operation

---

## Applications

- **Driver Monitoring Systems** — fatigue-triggered warning for cars and commercial trucks
- **Long-Haul Vehicle Compliance** — hardware alert for regulatory fatigue monitoring mandates
- **Automotive Safety** — supplementary layer alongside eye-blink / lane-departure systems
- **Industrial & Agricultural Machinery** — operator inactivity detection on cranes, harvesters
- **Embedded Systems Education** — ADC interfacing, GPIO control, and threshold-based FSM design on LPC1768



---

## Key Learnings

- Register-level ADC configuration on LPC1768 — `PCONP`, `PINSEL1`, `ADCR`, `ADGDR`
- GPIO output control and direct buzzer drive within microcontroller current limits
- Embedded C firmware development, compilation, and `.hex` generation in Keil µVision5
- Threshold-based real-time analog monitoring with level-triggered alert logic
- Complete ISP firmware flashing workflow using Flash Magic (no JTAG required)
- LPC1768 peripheral clock tree (`PCONP`) and pin multiplexing (`PINCON`) configuration

---

