# GNSS Receiver Fault Detection, Diagnosis and Recovery System

## Overview

This project is a **C++-based simulation of a GNSS (Global Navigation Satellite System) receiver**. It demonstrates how a receiver can manage its operating states, detect faults, diagnose issues, select recovery actions, and verify whether recovery was successful.

The project uses a Finite State Machine (FSM) to control receiver operations and prevent invalid state transitions.

## Features

- **Receiver State Management:** Implements the GNSS receiver lifecycle using a Finite State Machine.
- **Fault Detection:** Detects different receiver faults based on the current operating state.
- **Fault Diagnosis:** Identifies the detected fault and recommends an appropriate recovery action.
- **Recovery Action Selection:** Selects a suitable recovery procedure based on the fault.
- **Recovery Execution:** Executes the selected recovery action.
- **Recovery Verification:** Checks whether the receiver has successfully recovered.
- **Receiver Restart:** Resets the receiver to its initial POWER_OFF state.
- **GNSS Condition Monitoring:** Simulates satellite count, GNSS fix availability, and navigation data validity.

## Receiver State Flow

```text
       POWER_OFF
           |
           v
         BOOTING
           |
           v
  GNSS_INITIALIZATION
           |
           v
       ACQUIZATION
           |
           v
        TRACKING
           |
           v
 GNSS_NAVIGATION_READY
```

## Supported Faults

| Fault | Description |
|---|---|
| GNSS_INIT_FAILURE | GNSS initialization failure |
| ACQUIZATION_TIMEOUT | Satellite acquisition timeout |
| FIX_LOST | Loss of GNSS position fix |
| INVALID_GNSS_DATA | Invalid navigation data |

## Recovery Mechanism

The project follows a structured recovery process:

```text
Fault Detection
      |
      v
Fault Diagnosis
      |
      v
Recovery Action Selection
      |
      v
Recovery Execution
      |
      v
Recovery Verification
      |
      v
Recovery Successful / Failed
```

A recovery action is not considered successful immediately after execution. The receiver conditions are checked during verification, and the fault is cleared only when recovery is successful.

## Technologies Used

- C++
- Object-Oriented Programming
- Enumerations
- Finite State Machine (FSM)
- Conditional Logic
- Fault Detection and Recovery Concepts

## Compilation

Compile the source code using GCC:

```bash
g++ -Wall -Wextra -std=c++11 gnss_receiver.cpp -o gnss
```

## Execution

```bash
./gnss
```

The program displays a menu through which the user can operate the receiver, simulate faults, execute recovery actions, and verify recovery status.

## Learning Outcomes

Through this project, I explored:

- Implementing a Finite State Machine.
- Managing state transitions.
- Applying fault detection and diagnosis concepts.
- Designing recovery mechanisms.
- Separating recovery execution from recovery verification.
- Using C++ classes and enumerations to organize system behavior.

## Project Scope

This is a software simulation intended for learning and demonstrating embedded-system concepts. It does not communicate with actual GNSS hardware or process real satellite signals.

## Future Improvements

- Add logging for state transitions and fault events.
- Introduce recovery attempt limits.
- Add fault history tracking.
- Integrate simulated GNSS input data.
