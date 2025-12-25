import threading    # for threading operations 
import time         # for time operations (sleep)
import random       # for random operations (sleep time generation)
from collections import deque  # for FIFO queue

#   Counting Semaphore class with FIFO fairness
#   Uses blocking instead of busy-waiting
class CountingSemaphore:
    def __init__(self, value=3):
        self.value = value  # Number of available slots
        self.mutex = threading.Lock()  # Mutex for protecting value and queue
        self.waiting_queue = deque()  # FIFO queue for waiting threads

    #   wait() - P operation
    #   If value > 0: decrement and continue
    #   If value = 0: block thread until signaled (no busy-waiting)
    def wait(self):
        event = threading.Event()  # Event for blocking this thread
        
        with self.mutex:
            if self.value > 0:
                self.value -= 1  # Decrement available slots
                return  # Continue without blocking
            else:
                self.waiting_queue.append(event)  # Add to FIFO queue
        
        event.wait()  # Block until signaled (no busy-waiting)

    #   signal() - V operation
    #   If threads waiting: wake up next thread in queue (FIFO)
    #   If no threads waiting: increment value
    def signal(self):
        with self.mutex:
            if self.waiting_queue:
                event = self.waiting_queue.popleft()  # Get next waiting thread (FIFO)
                event.set()  # Wake up the thread
            else:
                self.value += 1  # Increment available slots

# Global semaphore with value = 3
semaphore = CountingSemaphore(3)

# Lock for thread-safe printing
print_lock = threading.Lock()

#   Thread-safe print function to prevent interleaved output
def thread_safe_print(message):
    with print_lock:
        print(message)

#   Thread function that enters critical section, prints thread ID,
#   sleeps for a short time, then exits critical section.
def thread_function(thread_id):
    thread_safe_print(f"Thread {thread_id} trying to enter critical section...")
    
    semaphore.wait()  # P operation - acquire semaphore
    
    thread_safe_print(f"Thread {thread_id} ENTERED critical section (slots used: {3 - semaphore.value}/3)")
    
    sleep_time = random.uniform(0.1, 0.3)
    time.sleep(sleep_time)  # Simulate work
    
    thread_safe_print(f"Thread {thread_id} EXITING critical section (slept {sleep_time:.2f}s)")
    
    semaphore.signal()  # V operation - release semaphore
    
    thread_safe_print(f"Thread {thread_id} released semaphore")

#   Creates 5 threads that compete for 3 semaphore slots
def main():
    threads = []
    num_threads = 5
    
    print("=== Counting Semaphore with FIFO Fairness Demonstration (Python) ===")
    print(f"Number of threads: {num_threads}")
    print(f"Semaphore value: 3 (max 3 threads in critical section)\n")
    
    # Create threads
    for i in range(num_threads):
        thread = threading.Thread(target=thread_function, args=(i,))
        threads.append(thread)
    
    # Start all threads
    for thread in threads:
        thread.start()
    
    # Wait for all threads to complete
    for thread in threads:
        thread.join()
    
    print("\n=== All threads completed successfully ===")

main()