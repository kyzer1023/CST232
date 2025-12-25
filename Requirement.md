# Operating Systems Assignment - Mutual Exclusion

## Question 1: Test-and-Set Implementation

In operating systems, the **Test-and-Set instruction** is used to implement mutual exclusion.

For this assignment, you must simulate the Test-and-Set instruction in a multithreaded environment.

### Task 1: Implement the Test-and-Set Function

Write a function `test_and_set(lock)` that:
- **Returns** the previous value of the lock
- **Atomically sets** the lock to 1 (busy)

**Requirements:** Give detailed explanations of the function.

### Task 2: Demonstrate Mutual Exclusion

Create a program with **5 threads**, where each thread:
- Tries to enter the critical section using `acquire()`
- Prints its thread ID inside the critical section
- Sleeps for a short time
- Exits using `release()`

#### Run your program and submit:
- Your full code
- A screenshot of the program output
- A detailed explanation showing:
  - How Test-and-Set ensures mutual exclusion
  - Why busy-waiting is inefficient

## Question 2: Counting Semaphore with FIFO Fairness

### Task 1: Implement a Counting Semaphore

Implement a custom **semaphore class** that controls access to a shared resource.

#### Class Requirements:
- **Internal integer variable**: `value` initialized to **3** (representing three available slots)
- **Queue structure**: FIFO data structure to store waiting threads
- **Functions**:
  - `wait()` (P operation)
  - `signal()` (V operation)

#### wait() Operation:
- If `value > 0`: decrement `value` and continue
- If `value = 0`: place thread in waiting queue and **block** (put to sleep)
- **Must NOT use busy-waiting** - use proper blocking/waking mechanisms

#### signal() Operation:
- If threads are waiting in queue: wake up the **next thread** (maintain FIFO ordering)
- If no threads waiting: increment `value`

**Implementation Note:** Rely on proper blocking/waking mechanisms provided by the threading or synchronization primitives, not busy-waiting.

### Task 2: Demonstrate Mutual Exclusion with 5 Threads

Create **5 threads** and run the program.

#### Program Requirements:
- Initialize counting semaphore with `value = 3`
- Create five separate threads that compete for the three available slots
- Start all threads concurrently
- Semaphore ensures **no more than 3 threads** enter critical section simultaneously
- Remaining threads wait until a slot becomes available
- Use `join()` to wait for all threads to complete 
- Display confirmation message when all threads finish

#### Run your program and submit:
- Your full code
- A screenshot of the program output
- A detailed explanation showing:
  - Why a counting semaphore is needed instead of a binary semaphore
  - How FIFO fairness prevents starvation
  - How your code ensures mutual exclusion and fairness