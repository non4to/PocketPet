# PocketPet — Embedded Virtual Pet

**A standalone virtual pet device developed from the ground up using C and the ESP32-C3.**

PocketPet is a personal embedded systems project focused on building a complete interactive device that responds to user input and its physical environment.

The goal is to develop a virtual creature with autonomous behaviors, needs, persistent state, and environmental awareness, all running on a standalone microcontroller-based device!

## Project Vision

The final device will feature:

- **Interactive Virtual Pet:** A creature with needs, behavioral states, and autonomous activities.
- **Graphical Interface:** A custom graphics implementation running on an ST7789 TFT display.
- **Physical Interaction:** A button interface for interacting with the virtual creature.
- **Environmental Awareness:** A BME280 sensor providing temperature, humidity, and atmospheric pressure measurements.
- **Persistent State:** Non-volatile storage to preserve the creature's state across power cycles.
- **Standalone Operation:** Battery-powered operation without requiring a permanent connection to a computer.

## Hardware

The project is built around the following components:

| Component | Purpose |
|---|---|
| Seeed Studio XIAO ESP32-C3 | Main microcontroller |
| ST7789 TFT Display (1.5") | Graphical interface |
| Tactile Buttons | User input |
| BME280 | Environmental sensing |
| Battery | Portable power supply |
| Protoboard | Hardware prototyping |

## Technology Stack

- **Language:** C
- **Microcontroller:** ESP32-C3 (RISC-V)
- **Framework:** ESP-IDF
- **Development Environment:** ExpressIF IDE

## Development Roadmap

The project follows a milestone-based development process:

| Milestone | Description |
|---|---|
| 0 | Hardware preparation and development environment |
| 1 | Input system |
| 2 | Display and graphics |
| 3 | Virtual pet simulation |
| 4 | Persistence and autonomy |
| 5 | Physical environment integration |
| 6 | Engineering refinement |

Development is ongoing. Individual milestones are validated through implementation and testing rather than compilation alone.

For detailed tasks, learning objectives, and completion criteria, see the [Development Roadmap](Journal/RoadMap.md).

## Repository Structure

```text
PocketPet/
├── Projects/             # Firmware source code - Code used in milestones
│   └──            
│
├── Journal/
│   ├── Posts/            # Development journal
│   └── RoadMap.md        # Project roadmap
│
└── README.md
```

The repository separates firmware implementation from project documentation.

The development journal records experiments, technical investigations, implementation decisions, challenges, and lessons learned throughout the project.

## Development Approach

The project follows an iterative engineering workflow:

1. **Research:** Study hardware documentation, datasheets, and relevant technical concepts.
2. **Design:** Define the implementation strategy and software structure.
3. **Implementation:** Develop the firmware and hardware interfaces.
4. **Validation:** Test functionality on the actual hardware.
5. **Review:** Evaluate implementation decisions, limitations, and possible improvements.
6. **Documentation:** Record relevant findings and technical decisions.

## Project Philosophy

PocketPet is more than a virtual pet. It is an opportunity to explore the complete development lifecycle of an embedded device.

**The objective is not simply to make the device work, but to understand, design, implement, debug, and optimize the systems that make it work.**