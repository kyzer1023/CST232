#include <iostream>
#include <windows.h>
#include <queue>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <string>

// Critical section for thread-safe console output
CRITICAL_SECTION cout_cs;

// Counting Semaphore class with FIFO fairness
class CountingSemaphore {
private:
    int value;  // Number of available slots
    CRITICAL_SECTION mutex;  // Mutex for protecting value and queue
    std::queue<HANDLE> waiting_queue;  // FIFO queue for waiting threads

public:
    // Constructor - initialize semaphore with given value
    CountingSemaphore(int initial_value = 3) : value(initial_value) {
        InitializeCriticalSection(&mutex);
    }

    // Destructor - cleanup critical section
    ~CountingSemaphore() {
        DeleteCriticalSection(&mutex);
    }

    // wait() - P operation
    // If value > 0: decrement and continue
    // If value = 0: block thread until signaled (no busy-waiting)
    void wait() {
        HANDLE event = NULL;

        EnterCriticalSection(&mutex);
        if (value > 0) {
            value--;  // Decrement available slots
            LeaveCriticalSection(&mutex);
            return;  // Continue without blocking
        } else {
            event = CreateEvent(NULL, FALSE, FALSE, NULL);  // Create event for blocking
            waiting_queue.push(event);  // Add to FIFO queue
            LeaveCriticalSection(&mutex);
        }

        WaitForSingleObject(event, INFINITE);  // Block until signaled (no busy-waiting)
        CloseHandle(event);
    }

    // signal() - V operation
    // If threads waiting: wake up next thread in queue (FIFO)
    // If no threads waiting: increment value
    void signal() {
        EnterCriticalSection(&mutex);
        if (!waiting_queue.empty()) {
            HANDLE event = waiting_queue.front();  // Get next waiting thread (FIFO)
            waiting_queue.pop();
            SetEvent(event);  // Wake up the thread
        } else {
            value++;  // Increment available slots
        }
        LeaveCriticalSection(&mutex);
    }

    // Get current value (for display purposes)
    int get_value() {
        EnterCriticalSection(&mutex);
        int v = value;
        LeaveCriticalSection(&mutex);
        return v;
    }
};

// Global semaphore with value = 3
CountingSemaphore semaphore(3);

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

    thread_safe_print("Thread " + std::to_string(thread_id) + " trying to enter critical section...");

    semaphore.wait();  // P operation - acquire semaphore

    std::ostringstream oss1;
    oss1 << "Thread " << thread_id << " ENTERED critical section (slots used: " << (3 - semaphore.get_value()) << "/3)";
    thread_safe_print(oss1.str());

    srand(static_cast<unsigned int>(time(NULL)) + thread_id);
    double sleep_time = 0.1 + (rand() % 200) / 1000.0;
    Sleep(static_cast<DWORD>(sleep_time * 1000));  // Simulate work

    std::ostringstream oss2;
    oss2 << std::fixed << std::setprecision(2);
    oss2 << "Thread " << thread_id << " EXITING critical section (slept " << sleep_time << "s)";
    thread_safe_print(oss2.str());

    semaphore.signal();  // V operation - release semaphore

    thread_safe_print("Thread " + std::to_string(thread_id) + " released semaphore");

    return 0;
}

int main() {
    const int num_threads = 5;  // Number of threads
    HANDLE threads[num_threads];  // Array of thread handles

    InitializeCriticalSection(&cout_cs);  // Initialize critical section for thread-safe printing

    std::cout << "=== Counting Semaphore with FIFO Fairness Demonstration (C++) ===" << std::endl;
    std::cout << "Number of threads: " << num_threads << std::endl;
    std::cout << "Semaphore value: 3 (max 3 threads in critical section)" << std::endl << std::endl;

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

    std::cout << std::endl << "=== All threads completed successfully ===" << std::endl;

    DeleteCriticalSection(&cout_cs);

    return 0;
}

