# RTOS Event Monitor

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
    subgraph Hardware
        BTN["User Button (PC13)"]
        LED["Status LED (PA5)"]
        UART["UART (USART2)"]
    end

    subgraph RTOS["FreeRTOS Tasks"]
        ISR["GPIO EXTI Interrupt"]
        EQ["Event Queue"]
        ET["Event Task"]
        MT["Monitor Task"]
        CT["Control Task"]
        COM["Communication Task"]
    end

    subgraph Application["Application Layer"]
        APP["Event Handler"]
        STATE["System State"]
        MUTEX["System Mutex"]
        STATS["Latency Statistics"]
    end

    DWT["DWT Cycle Counter"]

    BTN --> ISR
    ISR --> EQ
    ISR -. "Capture timestamp" .-> DWT
    EQ --> ET
    ET --> APP
    MT -->|"Warning / Fault events"| EQ
    APP --> STATE
    APP --> STATS
    APP <--> MUTEX
    CT -->|"Read state"| STATE
    CT --> LED
    COM -->|"Read state and statistics"| STATE
    COM -->|"Read latency data"| STATS
    COM --> UART
    DWT -. "Cycle measurements" .-> APP
    DWT -. "Runtime statistics" .-> COM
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

## Hardware and Tools

- STM32 NUCLEO-F401RE
- ARM Cortex-M4
- STM32CubeIDE and STM32CubeMX
- FreeRTOS
- STM32 HAL and custom register-level drivers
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

## Future Work

- Extend latency testing across different task priorities and workloads.
- Test queue overflow and event handling under higher event rates.
- Improve runtime performance reporting.

