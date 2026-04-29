**350-character description:**

A C++ simulation comparing SJF (Shortest Job First) and Round Robin CPU scheduling algorithms. Tests multiple process scenarios to measure Waiting Time, Turnaround Time, and Completion Time — demonstrating the Convoy Effect in SJF and fairness advantages of Round Robin with configurable Time Quantum.

---

# SJF & Round Robin CPU Scheduling Algorithm Simulation

## Overview

This project is a C++ simulation developed for the Operating Systems course at Istanbul Rumeli University. It implements and compares two fundamental CPU scheduling algorithms — **Shortest Job First (SJF)** and **Round Robin (RR)** — under multiple real-world process scenarios. The goal is to go beyond theoretical definitions and demonstrate how each algorithm behaves on actual process queues, with measurable performance data for every test case.

CPU scheduling is one of the most critical responsibilities of any operating system. When multiple processes compete for limited processor time, the scheduling algorithm determines who runs, when, and for how long. Choosing the wrong algorithm for a given workload can lead to poor user experience, process starvation, or wasted CPU cycles. This project makes those tradeoffs visible and measurable.

---

## Algorithms Implemented

### Shortest Job First (SJF) — Non-Preemptive

SJF selects the process with the smallest Burst Time from the ready queue and runs it to completion before moving on. Once a process starts, it cannot be interrupted — making this a non-preemptive algorithm.

**Strengths:**
- Mathematically minimizes average Waiting Time
- Highly efficient when all processes arrive simultaneously and burst times are known
- Produces optimal throughput when jobs are ordered from shortest to longest

**Weaknesses:**
- Susceptible to the **Convoy Effect**: if a long process arrives first, all shorter processes behind it are blocked until it finishes
- Can cause **Starvation** — short processes arriving after a long one may wait indefinitely in high-load systems
- Requires knowing Burst Time in advance, which is not always realistic

### Round Robin (RR) — Preemptive

Round Robin assigns each process a fixed time slice called the **Time Quantum**. When a process exhausts its quantum without finishing, it is forcibly moved to the back of the ready queue and the next process gets the CPU. This continues cyclically until all processes complete.

**Strengths:**
- Completely **fair** — no process can monopolize the CPU
- Eliminates starvation by design
- Ideal for **interactive systems** where response time matters more than raw throughput
- Naturally handles mixed workloads with both short and long processes

**Weaknesses:**
- Frequent context switches introduce overhead
- A poorly chosen Time Quantum can degrade performance: too small causes excessive switching, too large approaches FCFS behavior
- Average Turnaround Time can be higher than SJF in certain scenarios

---

## Performance Metrics

Each algorithm is evaluated using three standard OS scheduling metrics:

| Metric | Formula | What it measures |
|---|---|---|
| Completion Time (CT) | — | When the process finishes execution |
| Turnaround Time (TAT) | CT − AT | Total time from arrival to completion |
| Waiting Time (WT) | TAT − BT | Time spent waiting in the ready queue |

Average WT and average TAT are the primary comparison criteria across all test scenarios.

---

## Test Scenarios & Results

### Scenario 1 — Convoy Effect Demonstration

A long process arrives first, followed immediately by a short one. This is the classic case where SJF fails.

```
P1: AT=0, BT=100   P2: AT=2, BT=20   Quantum=20
```

| Algorithm | Avg Waiting Time | Avg Turnaround Time |
|---|---|---|
| SJF | 49 | 109 |
| Round Robin | 19 | 79 |

Round Robin reduced average waiting time by more than 2x. P2 was able to interleave with P1's execution instead of waiting 100 time units for it to finish.

---

### Scenario 2 — SJF Advantage

Processes arrive simultaneously, already ordered from shortest to longest. Time Quantum is very small, causing Round Robin to switch excessively.

```
P1: AT=0, BT=10   P2: AT=0, BT=20   P3: AT=0, BT=30   Quantum=5
```

| Algorithm | Avg Waiting Time | Avg Turnaround Time |
|---|---|---|
| SJF | 13.33 | 33.33 |
| Round Robin | 21.67 | 41.67 |

SJF wins here because the input is already in optimal order and Round Robin's small quantum causes unnecessary interruptions that add overhead without any fairness benefit.

---

### Scenario 3 — Three-Process Mixed Workload

One very long process arrives first, followed by two short processes at slightly later times. This scenario most clearly exposes SJF's starvation problem.

```
P1: AT=0, BT=80   P2: AT=2, BT=20   P3: AT=4, BT=10   Quantum=20
```

| Algorithm | Avg Waiting Time | Avg Turnaround Time |
|---|---|---|
| SJF | 54.67 | 91.33 |
| Round Robin | 28 | 64.67 |

P3, despite needing only 10 time units of CPU, was forced to wait 90 time units under SJF because P1 blocked the queue entirely. Round Robin allowed P3 to complete much earlier by interleaving execution.

---

## Key Takeaways

The simulation results confirm what OS theory predicts — but seeing the numbers side by side makes the tradeoffs concrete:

- **SJF minimizes average waiting time** when process burst times are already sorted and arrive simultaneously. It is the theoretically optimal algorithm for throughput in ideal conditions.
- **Round Robin provides fairness** at the cost of slightly higher average turnaround time. In mixed or unpredictable workloads, it consistently outperforms SJF because no single process can starve others.
- **Time Quantum selection is critical for Round Robin.** A quantum that is too small amplifies context-switch overhead. A quantum that matches or exceeds the average burst time effectively degrades into FCFS.
- **There is no universally best algorithm.** The right choice depends entirely on the workload characteristics and system priorities — throughput vs. responsiveness, batch vs. interactive.

This is why modern operating systems use hybrid approaches: Linux's Completely Fair Scheduler (CFS) and Windows' multilevel feedback queue both draw on ideas from both paradigms.

---

## Technologies Used

- **Language:** C++
- **Libraries:** `<iostream>`, `<iomanip>`
- **Data Structure:** Custom `Islem` struct holding process ID, Arrival Time, Burst Time, remaining time, and Completion Time
- **Input:** Console-driven — user enters process count, AT/BT pairs, and Time Quantum at runtime

---

## How to Run

```bash
g++ -o scheduler main.cpp
./scheduler
```

Then follow the prompts:
```
Islem sayisi: 3
Islem 1 [AT BT]: 0 80
Islem 2 [AT BT]: 2 20
Islem 3 [AT BT]: 4 10
Quantum: 20
```

The program will output a formatted table for both SJF and Round Robin, including CT, TAT, WT per process and averages.

---

*Istanbul Rumeli University — BLG305 Operating Systems, 2025–2026 Fall Semester*
