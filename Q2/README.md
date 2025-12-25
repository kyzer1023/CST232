# Q2: Counting Semaphore with FIFO Fairness Implementation

This folder contains implementations of a Counting Semaphore with FIFO fairness in both C++ and Python.

## Files

- `counting_semaphore.cpp` - C++ implementation using Windows API
- `counting_semaphore.py` - Python implementation using threading module

## Task 1: Counting Semaphore Class

### How Counting Semaphore Works

The `CountingSemaphore` class controls access to a shared resource with:
1. **value** initialized to 3 (representing three available slots)
2. **FIFO queue** to store waiting threads
3. **wait()** and **signal()** operations

```
CountingSemaphore:
    value = 3           // Available slots
    mutex               // Protects value and queue
    waiting_queue       // FIFO queue for blocked threads
```

### wait() - P Operation

```
wait():
    if value > 0:
        value--         // Decrement and continue
    else:
        add thread to waiting_queue
        block thread    // No busy-waiting!
```

### signal() - V Operation

```
signal():
    if waiting_queue not empty:
        wake up next thread (FIFO)
    else:
        value++         // Increment available slots
```

## Task 2: Mutual Exclusion Demonstration

### Why a Counting Semaphore Instead of Binary Semaphore

- **Binary semaphore**: Only allows 1 thread in critical section (value = 0 or 1)
- **Counting semaphore**: Allows N threads (value = N)
- **Our case**: `value = 3` allows up to 3 threads simultaneously
- **Use case**: Managing limited resources (e.g., 3 database connections, 3 buffer slots)

### How FIFO Fairness Prevents Starvation

- Threads are added to a **queue** when they can't enter
- When a slot becomes available, the **first waiting thread** gets it
- No thread can be "skipped" - everyone gets their turn in order
- Without FIFO: a thread could wait forever while others keep jumping ahead

### How the Code Ensures Mutual Exclusion and Fairness

1. **Mutex protection**: All access to `value` and `queue` is protected
2. **Atomic operations**: No race conditions when checking/modifying value
3. **Blocking instead of busy-waiting**: Threads sleep when waiting
4. **FIFO queue**: Threads wake up in the order they arrived

## How to Compile and Run

### C++ (Windows)

```bash
# Compile
g++ -o counting_semaphore.exe counting_semaphore.cpp

# Run
./counting_semaphore.exe
```

### Python

```bash
python counting_semaphore.py
```

## Expected Output

The output will show:
1. Each thread attempting to enter the critical section
2. Up to **3 threads** in the critical section simultaneously
3. Remaining threads wait until a slot becomes available
4. Threads exit and release the semaphore
5. Waiting threads enter in **FIFO order**

This demonstrates that **mutual exclusion is achieved** with a counting semaphore allowing up to 3 concurrent threads, while **FIFO fairness** ensures no thread starves.

