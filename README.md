# RTOS Event Monitor
Personal project, developed in September 2026 and uploaded to GitHub in December 2026.

A FreeRTOS-based event monitoring system developed on the STM32 NUCLEO-F401RE, with a focus on interrupt handling, task scheduling and performance measurement.

## Overview

Embedded systems often need to respond to multiple events while executing background tasks. This project explores how an RTOS can manage these operations while maintaining responsiveness under different processor workloads.

The system uses FreeRTOS to handle hardware and software events through multiple tasks. It also measures event-processing latency and task runtime to study the effect of CPU load on system performance.

## Problem Statement

How can an embedded system handle multiple asynchronous events while ensuring that time-critical operations remain responsive, even when background tasks are running?

## Implementation

The application is built around the following components:

- **GPIO interrupts:** Detect button presses and generate events, with software debouncing.
- **Message queues:** Transfer timestamped events from interrupt context to the EventTask.
- **FreeRTOS tasks:** Separate event processing, system monitoring, LED control and UART communication.
- **Mutexes:** Protect shared system state and latency statistics.
- **DWT cycle counter:** Measure the time between interrupt event timestamping and task-level processing.
- **Runtime statistics:** Monitor individual task CPU runtime and evaluate system behaviour under CPU stress.


## System Architecture

```mermaid

flowchart TD
    A["User presses button"] --> B["GPIO interrupt detects press"]
    B --> C["Event is timestamped and added to queue"]

    D["Monitor Task<br/>Generates warning and fault events"] --> C

    C --> E["Event Task<br/>Reads events from queue"]
    E --> F["Application Logic<br/>Processes event and updates state"]

    F --> G["System State<br/>IDLE / RUNNING / WARNING / FAULT"]

    G --> H["Control Task<br/>Updates LED"]
    H --> I["LED indicates current state"]

    G --> J["Communication Task"]
    F --> J
    J --> K["UART<br/>State and latency statistics"]

    L["DWT Cycle Counter<br/>Measures execution cycles"] -.-> F
    L -.-> J

```

## RTOS Tasks

| Task | Priority | Function |
|---|---|---|
| EventTask | High | Processes events and updates system state |
| ControlTask | Above Normal | Controls LED based on system state |
| MonitorTask | Normal | Generates warning and fault events |
| CommTask | Low | Reports state and performance data over UART |
| CPUStressTask | Low | Generates background CPU load |
| defaultTask | Normal | Default background task |

## Performance Results

The system was tested under normal operating conditions and with an additional CPU-intensive task.

| Metric | Normal | CPU Stress |
|---|---:|---:|
| Minimum event latency | 15 µs | 15 µs |
| Average displayed latency | 15 µs | 15 µs |
| Maximum event latency | 20 µs | 24 µs |
| Recorded events | 28 | 20 |

**CPU runtime observations:**
- Normal operation: approximately 96% idle task runtime.
- CPU stress: approximately 96% runtime attributed to CPUStressTask.

Latency is measured from the timestamp captured in the GPIO interrupt callback to entry into the EventTask event handler. It does not include the complete button-to-LED response time.

These values are observed results from the development board and are not worst-case timing guarantees.

## Notes and Limitations

- The button interrupt uses a rising edge. The B1 button reads low when pressed, so events are generated on release.
- Warning and fault events are scripted for demonstration and occur once each, about 10 s and 20 s after reset.
- The LED is off in both IDLE and FAULT, so these states must be told apart through UART.
- Runtime percentages are only valid for about the first 51 s after reset, because the 32-bit cycle counter wraps at 84 MHz.
- The `state_*.jpg` screenshots are from an earlier firmware version, so their output format differs from the current code.
- The latency results come from a small number of button presses (28 normal, 20 under stress).

## Hardware and Tools

- STM32 NUCLEO-F401RE
- ARM Cortex-M4
- STM32CubeIDE and STM32CubeMX
- FreeRTOS
- STM32 HAL, used by the running application
- Register-level GPIO and UART drivers, written for learning and not yet integrated or tested in the application
- ST-LINK debugger
- UART serial terminal

## Project Structure

```text
RTOS_Event_Monitor/
├── Core/
├── Drivers/
├── Middlewares/
├── Application/
│   ├── Inc/
│   └── Src/
├── CustomDrivers/
│   ├── HAL/
│   └── Register_Level/
└── Documentation/
    └── Images/
```

## Building and Running

1. Clone the repository.
2. Open the project in STM32CubeIDE.
3. Build the project.
4. Connect the NUCLEO-F401RE through ST-LINK and flash the firmware.
5. Open a serial terminal at 115200 baud to view system states and performance measurements.
   
To run the CPU stress test, uncomment the CPUStressTask creation line in `Core/Src/freertos.c`, then rebuild and flash.

## Future Work

- Extend latency testing across different task priorities and workloads.
- Test queue overflow and event handling under higher event rates.
- Improve runtime performance reporting.
- Integrate the register-level drivers and compare them with the HAL versions.

