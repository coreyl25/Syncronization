# Producer-Consumer Synchronization Lab

## Overview
This project implements three variations of the classic producer-consumer synchronization problem using POSIX threads, semaphores, and mutex locks in C. The implementations demonstrate proper thread synchronization techniques to prevent race conditions and ensure data integrity in concurrent environments.

## Problem Descriptions

### Part 1: Unbounded Buffer Producer-Consumer
- Multiple producers generate items and insert them into a dynamically growing buffer
- Multiple consumers remove and process items from the buffer
- Uses a linked list structure with no size constraints
- Synchronization: 1 mutex, 1 semaphore (items)

### Part 2: Bounded Buffer Producer-Consumer
- Fixed-size circular buffer with capacity limit
- Producers block when buffer is full
- Consumers block when buffer is empty
- Synchronization: 1 mutex, 2 semaphores (empty, full)

### Part 3: Multiple Producer-Consumer Problem
- Two types of producers (Type-A and Type-B)
- Two types of consumers (Type-A and Type-B)
- Type-A consumers only consume Type-A items
- Type-B consumers only consume Type-B items
- Synchronization: 1 mutex, 3 semaphores (empty, full_A, full_B)

## Compilation

### Compile All Programs
```bash
make all
```

### Run Unbounded Buffer
```bash
./unbounded_buffer
```

### Run Bounded Buffer
```bash
./bounded_buffer
```

### Run Multiple Producer-Consumer
```bash
./multiple_prodcon
```
