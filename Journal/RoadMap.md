# PocketPet — Embedded Systems Development Roadmap

## Project Overview

Build a standalone virtual pet device that interacts with the user and its physical environment.

The virtual creature should have autonomous behaviors, evolving needs, persistent state, and environmental awareness through physical sensors.

**Components:**
- [x] XIAO ESP32 C3
- [x] 6 Tactile buttons: 4 Directionals, 1 Confirm, 1 Back
- [x] 1.5'' display 
- [x] Battery 
- [x] BME280 sensor (temperature, umidity, atmospheric preassure)
- [x] Protoboard 

### Main Learning Areas

- Embedded C/C++ development
- Hardware interfaces and communication protocols
- Firmware architecture
- Real-time systems and FreeRTOS
- Graphics programming
- State management and simulation
- Sensor integration
- Memory and power optimization

---

## Milestone 0 — Hardware Preparation and Architecture

**Objective:** Understand the hardware and establish the development environment.

| ID | Status | Task | Learning Objectives |
|---|---|---|---|
| 0.1 | Done! |Install and configure ESP-IDF | Toolchain |
| 0.2 | Done! | Create a project and compile an empty firmware | Build system / CMake |
| 0.3 | Done! | Understand the XIAO ESP32-C3 pinout | GPIO |
| 0.4 | Delayed | Identify ST7735S connections | Hardware interfaces |
    - Display not available yet!
| 0.5 | Done! | Create a Git repository | Version control |
| 0.6 | Done! | Document the initial architecture | Software design |

**Completion Criteria:** A successfully compiled project, organized source structure, and documented hardware connections.

## Milestone 1 — Input System

**Objective:** Process physical user input reliably.

| ID | Task | Learning Objectives |
|---|---|---|
| 1.1 | Done! | Read GPIO inputs | Digital input |
| 1.2 | Done! | Understand pull-up and pull-down resistors | Digital electronics |
| 1.3 | Done! | Implement button debouncing | Signal handling |
| 1.4 | Done! | Detect button press and release events | Input events |
| Extra | Done! | Used multiple buttons to change LED patterns | Input events |
| Extra | Done! | Implemented interruption to handle button presses and change patterns while they were executed | Input events |

**Completion Criteria:** Physical buttons generate reliable events without false readings.

## Milestone 2 — Display and Graphics

**Objective:** Draw graphics on the display without relying on ready-made game engines.

| ID | Task | Learning Objectives |
|---|---|---|
| 2.1 | Study SPI communication | Communication protocols |
| 2.2 | Initialize the ST7735S display | Device drivers |
| 2.3 | Draw individual pixels | RGB565 |
| 2.4 | Draw geometric shapes | Rasterization |
| 2.5 | Implement basic graphics primitives | Abstraction |
| 2.6 | Display sprites | 2D graphics |
| 2.7 | Measure display update time | Performance analysis |

**Completion Criteria:** Successfully draw and animate a virtual creature on the display.

## Milestone 3 — Virtual Pet Simulation

**Objective:** Develop the virtual creature independently of the graphical interface.

| ID | Task | Learning Objectives |
|---|---|---|
| 3.1 | Define the creature's attributes | Modeling |
| 3.2 | Define state evolution rules | Simulation |
| 3.3 | Implement time progression | Timers |
| 3.4 | Implement needs and requirements | State management |
| 3.5 | Implement behavioral states | Finite State Machines |
| 3.6 | Implement user interactions | Event-driven systems |
| 3.7 | Separate simulation and rendering | Software architecture |

**Completion Criteria:** The creature evolves independently of display refresh and rendering operations.

## Milestone 4 — Persistence and Autonomy

**Objective:** Make the virtual pet a persistent, autonomous entity.

| ID | Task | Learning Objectives |
|---|---|---|
| 4.1 | Study NVS and flash memory | Non-volatile storage |
| 4.2 | Save the creature's state | Serialization |
| 4.3 | Restore state after reboot | State recovery |
| 4.4 | Implement timestamp management | RTC / timekeeping |
| 4.5 | Calculate offline time progression | Temporal simulation |
| 4.6 | Handle unexpected reboots | System reliability |

**Completion Criteria:** The device can be powered off and restarted without losing the continuity of the virtual pet's simulation.

## Milestone 5 — Physical Environment Integration

**Objective:** Connect the virtual simulation to the physical world.

| ID | Task | Learning Objectives |
|---|---|---|
| 5.1 | Study I²C communication | Communication protocols |
| 5.2 | Identify and select a compatible sensor | Datasheet analysis |
| 5.3 | Read temperature measurements | Sensor drivers |
| 5.4 | Read humidity measurements | Sensor drivers |
| 5.5 | Implement noise filtering | Signal processing |
| 5.6 | Develop an environmental comfort model | Mathematical modeling |
| 5.7 | Integrate environmental data into the simulation | System integration |

**Completion Criteria:** Real environmental temperature changes influence the creature's behavior.

## Milestone 6 — Engineering and Refinement

**Objective:** Turn the prototype into a reliable, documented engineering project.

| ID | Task | Learning Objectives |
|---|---|---|
| 6.1 | Analyze RAM utilization | Memory profiling |
| 6.2 | Measure CPU utilization | Performance analysis |
| 6.3 | Measure power consumption | Power management |
| 6.4 | Implement low-power modes | Deep sleep |
| 6.5 | Test system behavior under failure conditions | Reliability engineering |
| 6.6 | Design and build an enclosure | Hardware prototyping |
| 6.7 | Document architecture and testing procedures | Engineering documentation |

**Completion Criteria:** A functional, documented, reproducible device.

---

## Development Workflow

Each task should follow a consistent engineering process:

1. **Problem Definition:** Understand what needs to be implemented.
2. **Research:** Identify relevant concepts, documentation, and datasheets.
3. **Design:** Decide how the feature should be implemented.
4. **Implementation:** Develop the solution independently.
5. **Review:** Analyze implementation decisions and potential issues.
6. **Validation:** Verify that the completion criteria have been met.

A successful compilation does not automatically mean a task is complete. Understanding the implementation and validating its behavior are essential.

## Development Principles

- Prefer understanding over copying implementations.
- Avoid unnecessary abstractions and dependencies.
- Keep hardware drivers independent from application logic.
- Separate simulation logic from graphical rendering.
- Measure performance instead of making assumptions.
- Document important architectural decisions.
- Use version control throughout development.
- Introduce new hardware only when required by a milestone.

## First Assignment — Hardware Investigation

Before writing firmware, investigate the ST7735S display module.

Find its datasheet or technical documentation and answer the following questions:

1. Which communication interface does it use?
2. What are the functions of SCK, MOSI, DC, and CS?
3. What does RGB565 mean?
4. What logic voltage does the module support?
5. Does the display controller have internal memory for storing pixel data?

**Deliverable:** A short hardware investigation document containing the answers and the sources consulted.

---

**Project Philosophy:** Build a real embedded device while developing the engineering skills required to design, implement, debug, optimize, and document embedded systems.