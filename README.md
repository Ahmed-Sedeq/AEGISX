# AEGIS X

Intelligent Distributed Industrial Monitoring, Control & Predictive Maintenance Platform.

## Repository layout

- `firmware/AEGIS_X_Firmware/` — the single Microchip Studio / AVR-GCC firmware project for both physical nodes.
- `hardware/` — verified hardware inventory, wiring and pin maps.
- `simulation/proteus/` — Proteus schematic, simulation notes and test evidence.
- `docs/` — project documentation, including firmware explanations.

## Firmware rule

AEGIS X uses **one maintained firmware codebase** and **two separately compiled HEX images**:

- `NODE_ID=1` builds for Node 01 (ETA32 development board).
- `NODE_ID=2` builds for Node 02 (standalone ATmega32A-PU).

Do not create duplicate application source trees for the two nodes. Node-specific hardware differences belong in configuration, while common application logic and drivers remain shared.

## Current status

The included firmware is the Milestone 1 motor PWM baseline. It is a starting point for compilation and simulation, not proof of a successful physical test. Pin mappings and board-specific connections must be checked against the actual hardware before powering it.
