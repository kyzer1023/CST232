import threading    # for threading operations 
import time         # for time operations (sleep)
import random       # for random operations (sleep time generation)

#   Simulates the Test-and-Set instruction atomically.
#   Returns the previous value of the lock and sets it to 1 (busy).
#   Uses Python's threading.Lock to ensure atomicity.
def test_and_set(lock_var):
    with lock_var['mutex']:
        prev_value = lock_var['value']
        lock_var['value'] = 1
        return prev_value

#   Simulates the Test-and-Set instruction atomically.
#   Returns the previous value of the lock and sets it to 1 (busy).
#   Uses Python's threading.Lock to ensure atomicity.
def acquire(lock_var):
    while test_and_set(lock_var) == 1:
        pass

#   Releases the lock by setting it to 0 (free).
#   Uses mutex to ensure atomic write.
def release(lock_var):
    with lock_var['mutex']:
        lock_var['value'] = 0


#   Thread function that enters critical section, prints thread ID,
#   sleeps for a short time, then exits critical section.
def thread_function(thread_id, lock_var):
    print(f"Thread {thread_id} trying to acquire lock...")
    
    acquire(lock_var)
    
    print(f"Thread {thread_id} ENTERED critical section")
    
    sleep_time = random.uniform(0.1, 0.3)
    time.sleep(sleep_time)
    
    print(f"Thread {thread_id} EXITING critical section (slept {sleep_time:.2f}s)")
    
    release(lock_var)
    
    print(f"Thread {thread_id} released lock")

#   Creates 5 threads that compete for the lock, demonstrating mutual exclusion.
def main():
    lock_var = {'value': 0, 'mutex': threading.Lock()}
    
    threads = []
    num_threads = 5
    
    print("=== Test-and-Set Mutual Exclusion Demonstration (Python) ===\n")
    
    for i in range(num_threads):
        thread = threading.Thread(target=thread_function, args=(i, lock_var))
        threads.append(thread)
    
    for thread in threads:
        thread.start()
    
    for thread in threads:
        thread.join()
    
    print("\n=== All threads completed ===")

main()