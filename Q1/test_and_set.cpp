#include <iostream>
#include <windows.h>
#include <atomic>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <string>

// Global lock flag - false = free, true = busy
std::atomic<bool> lock_flag(false);

// Critical section for thread-safe console output
CRITICAL_SECTION cout_cs;

// Test-and-Set: atomically read lock value and set to true, return old value
bool test_and_set(std::atomic<bool>& lock) {
    return lock.exchange(true, std::memory_order_acquire);
}

void acquire(std::atomic<bool>& lock) {
    // Busy-wait: keep spinning until we successfully acquire the lock
    while (test_and_set(lock)) {
        // Empty loop body - this is busy-waiting
        // The thread keeps checking the lock without doing useful work
    }
}

// Release: atomically set lock to false, release lock
void release(std::atomic<bool>& lock) {
    lock.store(false, std::memory_order_release);
}

// Thread-safe print function to prevent interleaved output
void thread_safe_print(const std::string& message) {
    EnterCriticalSection(&cout_cs);
    std::cout << message << std::endl;
    LeaveCriticalSection(&cout_cs);
}

// Thread function - each thread tries to enter critical section
DWORD WINAPI thread_function(LPVOID lpParam) {
    int thread_id = *(int*)lpParam; 
    delete (int*)lpParam;

    thread_safe_print("Thread " + std::to_string(thread_id) + " trying to acquire lock...");   // Print thread trying to acquire lock

    acquire(lock_flag);  // Acquire lock

    thread_safe_print("Thread " + std::to_string(thread_id) + " ENTERED critical section");  // Print thread entered critical section

    srand(static_cast<unsigned int>(time(NULL)) + thread_id);
    double sleep_time = 0.1 + (rand() % 200) / 1000.0;
    Sleep(static_cast<DWORD>(sleep_time * 1000));  // Sleep for sleep_time seconds

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << "Thread " << thread_id << " EXITING critical section (slept " << sleep_time << "s)";
    thread_safe_print(oss.str());  // Print thread exiting critical section

    release(lock_flag);  // Release lock

    thread_safe_print("Thread " + std::to_string(thread_id) + " released lock");  // Print thread released lock

    return 0;
}

int main() {
    const int num_threads = 5;  // Number of threads
    HANDLE threads[num_threads];  // Array of thread handles

    InitializeCriticalSection(&cout_cs);  // Initialize critical section for thread-safe printing

    std::cout << "=== Test-and-Set Mutual Exclusion Demonstration (C++) ===" << std::endl;
    std::cout << "Number of threads: " << num_threads << std::endl << std::endl;

    // Create threads
    for (int i = 0; i < num_threads; ++i) {
        int* thread_id = new int(i);
        threads[i] = CreateThread(NULL, 0, thread_function, thread_id, 0, NULL);

        if (threads[i] == NULL) {
            std::cerr << "Failed to create thread " << i << std::endl;
            return 1;
        }
    }

    WaitForMultipleObjects(num_threads, threads, TRUE, INFINITE);  // Wait for all threads to complete

    for (int i = 0; i < num_threads; ++i) {
        CloseHandle(threads[i]);  // Close thread handles
    }

    std::cout << std::endl << "=== All threads completed ===" << std::endl;  

    DeleteCriticalSection(&cout_cs);  

    return 0;  
}

