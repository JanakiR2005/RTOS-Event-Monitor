# RTOS-Based Real-Time Event Monitoring and Performance Analysis

An STM32F401RE-based embedded system implementing real-time event handling, task scheduling and runtime performance monitoring using FreeRTOS.

## 1. Problem Statement

Embedded systems frequently need to handle multiple asynchronous events while simultaneously executing background tasks. Ensuring timely event processing and predictable system behaviour under varying processor workloads is an important challenge in real-time embedded development.

## 2. Proposed Solution

This project implements a real-time event monitoring system using FreeRTOS on the STM32 NUCLEO-F401RE development board.

Hardware interrupts and software-generated events are communicated through an RTOS message queue and processed by prioritised tasks. System states are managed using mutex-based synchronisation, while LED indicators and UART diagnostics provide real-time feedback.

The system also incorporates performance monitoring using the ARM Cortex-M4 Data Watchpoint and Trace (DWT) cycle counter to measure interrupt-to-task processing latency and evaluate execution behaviour under CPU-intensive workloads.

## 3. Key Features

- **Multitasking:** Independent FreeRTOS tasks for event monitoring, processing, LED control, communication and CPU stress testing.
- **Interrupt-driven event handling:** GPIO external interrupts with button debouncing.
- **Inter-task communication:** Message queues for passing timestamped events.
- **Synchronisation:** Mutexes for protecting shared system state and performance statistics.
- **Performance measurement:** DWT cycle counter for measuring event-processing latency.
- **CPU stress testing:** Background CPU-intensive workload to evaluate scheduling behaviour.
- **Runtime statistics:** FreeRTOS task runtime monitoring and CPU utilisation analysis.
- **Driver implementation:** Custom HAL-based and register-level peripheral drivers.

## 4. Hardware and Software

| Category | Components |
|---|---|
| Microcontroller | STM32F401RE (ARM Cortex-M4) |
| Development board | STM32 NUCLEO-F401RE |
| RTOS | FreeRTOS |
| Development environment | STM32CubeIDE |
| Configuration | STM32CubeMX |
| Debugging | ST-LINK |
| Communication | UART (115200 baud) |
| Performance monitoring | ARM DWT cycle counter |

## 5. RTOS Task Architecture

| Task | Priority | Responsibility |
|---|---|---|
| EventTask | High | Processes queued events and updates system state |
| ControlTask | Above Normal | Controls LED indicators |
| MonitorTask | Normal | Generates warning and fault events |
| CommTask | Low | Reports system state and performance statistics over UART |
| CPUStressTask | Low | Generates artificial CPU workload for stress testing |
| defaultTask | Normal | Default background task |

## 6. Performance Evaluation

The system was evaluated under normal operating conditions and artificial CPU stress.

| Metric | Normal Operation | CPU Stress |
|---|---:|---:|
| Minimum event latency | 15 µs | 15 µs |
| Average displayed latency | 15 µs | 15 µs |
| Maximum event latency | 20 µs | 24 µs |
| Recorded events | 28 | 20 |

**CPU runtime observations:**

- Normal operation: approximately 96% idle CPU time.
- CPU stress: approximately 96% runtime attributed to CPUStressTask.

Latency represents the measured interval between capturing the GPIO interrupt timestamp and entering event-processing code in EventTask. It does not represent total physical button-to-LED response time.

*Results are observed measurements from the development-board tests, not guaranteed worst-case timing bounds.*

## 7. System Behaviour

The application supports the following system states:

- **IDLE:** System waiting for events.
- **RUNNING:** Normal operation.
- **WARNING:** Warning condition indicated by LED blinking.
- **FAULT:** Fault condition indicated by LED being switched off.

Button events allow state transitions and fault recovery.

## 8. Project Structure

```text
RTOS_Event_Monitor/
├── Core/
│   ├── Inc/
│   └── Src/
├── Drivers/
├── Middlewares/
├── Application/
│   ├── Inc/
│   └── Src/
├── CustomDrivers/
│   ├── HAL/
│   │   ├── LED/
│   │   ├── Button/
│   │   ├── UART/
│   │   └── Performance/
│   └── Register_Level/
│       ├── LED/
│       ├── Button/
│       └── UART/
└── Documentation/
    └── Images/
```

## 9. Build and Run

1. Clone this repository.
2. Open the project in STM32CubeIDE.
3. Build the project.
4. Connect the NUCLEO-F401RE board through ST-LINK.
5. Flash the firmware.
6. Open a serial terminal using 115200 baud, 8 data bits, no parity and 1 stop bit.
7. Observe system state transitions and runtime performance statistics.

## 10. Future Improvements

- Extended latency benchmarking under different workloads.
- More comprehensive queue overflow and synchronisation testing.
- Improved runtime performance visualisation.

---

**Technologies:** Embedded C · STM32 · ARM Cortex-M4 · FreeRTOS · HAL · Register-Level Programming · UART · RTOS Performance Analysis
