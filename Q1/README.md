# Q1: Test-and-Set Mutual Exclusion Implementation

This folder contains implementations of the Test-and-Set instruction for mutual exclusion in both C++ and Python.

## Files

- `test_and_set.cpp` - C++ implementation using Windows API and atomic operations
- `test_and_set.py` - Python implementation using threading module

## Task 1: Test-and-Set Function

### How Test-and-Set Works

The `test_and_set(lock)` function performs an **atomic** operation that:
1. **Returns** the previous value of the lock
2. **Sets** the lock to 1 (busy) in the same atomic operation

```
test_and_set(lock):
    prev = lock      // Read current value
    lock = 1         // Set to busy
    return prev      // Return previous value
```

### Why Atomicity is Critical

The read and write operations must happen as ONE indivisible operation. Without atomicity:
- Thread A reads lock = 0 (free)
- Thread B reads lock = 0 (free) before A can set it
- Both threads think they acquired the lock!
- **Race condition** - mutual exclusion violated

## Task 2: Mutual Exclusion Demonstration

### How Test-and-Set Ensures Mutual Exclusion

1. **Only one thread can succeed**: When multiple threads call `test_and_set()` simultaneously, only ONE will get the return value of 0 (lock was free). All others get 1 (lock was busy).

2. **Atomic acquisition**: The thread that gets 0 has atomically set the lock to 1, preventing any other thread from entering.

3. **Busy-waiting**: Other threads keep calling `test_and_set()` in a loop until the lock is released.

### Why Busy-Waiting is Inefficient

```python
while test_and_set(lock) == 1:
    pass  # Empty loop - wasting CPU cycles!
```

Problems with busy-waiting (spinlock):
- **CPU waste**: Thread continuously executes the loop, consuming CPU cycles
- **No useful work**: While waiting, the thread does nothing productive
- **Power consumption**: High CPU usage = more power consumed
- **Starvation risk**: In single-core systems, the lock holder may not get CPU time to release the lock
- **Better alternatives**: Sleep-based waiting, semaphores, condition variables

## How to Compile and Run

### C++ (Windows)

```bash
# Compile
g++ -o test_and_set.exe test_and_set.cpp

# Run
./test_and_set.exe
```

### Python

```bash
python test_and_set.py
```

## Expected Output

The output will show:
1. Each thread attempting to acquire the lock
2. Only ONE thread entering the critical section at a time
3. Thread exiting and releasing the lock
4. Next thread entering the critical section

This demonstrates that **mutual exclusion is achieved** - no two threads are ever in the critical section simultaneously.

