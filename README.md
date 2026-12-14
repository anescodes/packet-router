# Packet Queue Management in a Network

A simple network router simulation developed in **C** using dynamic data structures (Stack and Queue).

## 👥 Authors

- Ahmed Chelaifa
- Anes Touati
- Meryam Kh d iri
- Bahae Elmay

---

## 📌 Project Overview

In computer networks, routers receive data packets from different devices and temporarily store them before transmitting them to their destinations.

However, not all packets have the same priority. Some packets are urgent and must be transmitted before normal packets.

The goal of this project is to simulate a simplified router that manages two types of packets:

- **Urgent Packets:** Stored in a Stack and processed using the LIFO principle (Last In, First Out).
- **Normal Packets:** Stored in a Queue and processed using the FIFO principle (First In, First Out).

When the router transmits a packet, it always checks the urgent packet stack first. If urgent packets are available, the most recently received urgent packet is transmitted. Otherwise, the router transmits the first normal packet in the queue.

This project demonstrates how fundamental data structures can be applied to simulate a real-world networking concept.

---

## 🏗️ Project Architecture

The project follows a simplified Clean Architecture approach to keep the code organized, modular, and easy to maintain.

```text
packet-router/
│
├── src/
│   │
│   ├── domain/
│   │   └── packet.h
│   │
│   ├── data_structures/
│   │   ├── stack.h
│   │   ├── stack.c
│   │   ├── queue.h
│   │   └── queue.c
│   │
│   ├── services/
│   │   ├── router_service.h
│   │   └── router_service.c
│   │
│   └── presentation/
│       ├── menu.h
│       ├── menu.c
│       ├── display.h
│       └── display.c
│
├── tests/
│   ├── test_stack.c
│   ├── test_queue.c
│   └── test_router.c
│
├── main.c
├── Makefile
└── README.md
```

### Architecture Layers

**1. Domain Layer**

Contains the fundamental data model of the application.

- `packet.h`: Defines the Packet structure, including its ID, priority, and data.

**2. Data Structures Layer**

Implements the dynamic data structures used by the router.

- `stack.c / stack.h`: Manages urgent packets.
- `queue.c / queue.h`: Manages normal packets.

**3. Services Layer**

Contains the main application logic.

- `router_service.c`: Handles packet reception, packet transmission, and priority management.

**4. Presentation Layer**

Handles communication with the user.

- `menu.c`: Displays the interactive menu and handles user choices.
- `display.c`: Displays the contents of the Stack and Queue.

**5. Main Program**

`main.c` initializes the router and starts the simulation.

---

## ⚙️ Data Structures

### 1. Packet Structure

Each packet contains three attributes:

| Attribute | Description |
|---|---|
| `id` | Unique packet identifier |
| `priority` | 0 = Normal, 1 = Urgent |
| `data` | Symbolic packet data |

### 2. Urgent Packet Stack

The Stack follows the **LIFO (Last In, First Out)** principle.

The last urgent packet received is the first one transmitted.

Example:

```text
       TOP
    +--------+
    |   P3   |  ← Transmitted first
    +--------+
    |   P1   |
    +--------+
```

Main operations:

- `createStack()`
- `isEmptyStack()`
- `push()`
- `pop()`
- `topStack()`

### 3. Normal Packet Queue

The Queue follows the **FIFO (First In, First Out)** principle.

The first normal packet received is the first one transmitted.

Example:

```text
FRONT                 REAR
  ↓                     ↓
+------+   +------+   +------+
|  P1  | → |  P2  | → |  P3  |
+------+   +------+   +------+
```

Main operations:

- `createQueue()`
- `isEmptyQueue()`
- `enqueue()`
- `dequeue()`
- `frontQueue()`

---

## 🚀 Main Features

The application provides an interactive console menu:

```text
========== Packet Management Menu ==========

1. Receive a new packet
2. Transmit a packet
3. Display router state
0. Quit

=============================================
```

### 1. Receive a New Packet

The user enters the packet information and its priority.

- If priority = 1, the packet is pushed onto the urgent Stack.
- If priority = 0, the packet is added to the normal Queue.

### 2. Transmit a Packet

The router follows this priority logic:

1. Check whether the urgent Stack is empty.
2. If not empty, transmit and remove its top packet.
3. Otherwise, check the normal Queue.
4. If not empty, transmit and remove its first packet.
5. If both structures are empty, display:

```text
No packet to transmit.
```

### 3. Display Router State

Displays:

- All urgent packets (Top to Bottom).
- All normal packets (Front to Rear).

This allows users to monitor the router's current buffer state.

---

## 🧠 Key Concepts

This project demonstrates the practical application of:

- **Data Structures:** Stack, Queue, and Linked Lists.
- **Dynamic Memory Allocation:** `malloc()` and `free()`.
- **Pointers:** Managing dynamically allocated nodes.
- **Modular Programming:** Separating the application into independent modules.
- **Algorithm Design:** Implementing packet prioritization.
- **Memory Management:** Releasing allocated memory when packets are removed or when the application terminates.

---

## 🛠️ Technologies

- Programming Language: C
- Compiler: GCC
- Development Environment: Linux / Windows
- Build System: Makefile
- Data Structures: Linked Lists, Stack, Queue

---

## ▶️ Compilation and Execution

### Using GCC

Compile the project:

```bash
gcc main.c src/data_structures/stack.c \
src/data_structures/queue.c \
src/services/router_service.c \
src/presentation/menu.c \
src/presentation/display.c \
-o packet_router
```

Run the program:

```bash
./packet_router
```

### Using Makefile

If a Makefile is provided:

```bash
make
./packet_router
```

---

## 🧪 Testing

The project should be tested with different scenarios:

| Test | Expected Result |
|---|---|
| Receive a normal packet | Packet added to Queue |
| Receive an urgent packet | Packet pushed onto Stack |
| Transmit when urgent packets exist | Most recent urgent packet transmitted |
| Transmit when no urgent packets exist | First normal packet transmitted |
| Transmit when both structures are empty | Display "No packet to transmit" |
| Display router state | Show both structures correctly |

---

## 🎯 Project Objective

The main objective is to understand how Stack and Queue data structures work and how they can be combined to implement a simple packet prioritization mechanism.

By building this simulation, we gain practical experience with C programming, pointers, dynamic memory allocation, and modular software design.

---

**Academic Project — C Programming & Data Structures**