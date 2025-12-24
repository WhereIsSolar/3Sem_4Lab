#include "prim_sync.h"
#include <thread>
#include <chrono>

void SpinWait::spin_once() {
    if (spinCounter < 10) {
        ++spinCounter;
    } else if (spinCounter < 20) {
        std::this_thread::yield();
        ++spinCounter;
    } else {
        std::this_thread::sleep_for(std::chrono::nanoseconds(1));
        spinCounter = 0;
    }
}

void SpinWait::reset() { spinCounter = 0; }

void SpinLock::lock() {
    while (isLockedFlag.exchange(true, std::memory_order_acquire)) {
    }
}

void SpinLock::unlock() {
    isLockedFlag.store(false, std::memory_order_release);
}

void SpinWaitMutex::lock() {
    spinWaiter.reset();
    bool expectedUnlocked = false;

    while (!isLockedFlag.compare_exchange_weak(expectedUnlocked, true, std::memory_order_acquire))
    {
        expectedUnlocked = false;
        spinWaiter.spin_once();
    }
}

void SpinWaitMutex::unlock() {
    isLockedFlag.store(false, std::memory_order_release);
}

void Monitor::enter() {
    std::unique_lock<std::mutex> lock(monitorMutex);
    monitorCv.wait(lock, [this] {
        return isReady;
    });

    isReady = false;
}

void Monitor::exit() {
    std::lock_guard<std::mutex> lock(monitorMutex);
    isReady = true;
    monitorCv.notify_one();
}

CountingSemaphore::CountingSemaphore(unsigned int initial) : permits(initial) {}

void CountingSemaphore::acquire() {
    std::unique_lock<std::mutex> lock(semMutex);
    semCv.wait(lock, [this]
    { return permits > 0; }
    );
    --permits;
}

void CountingSemaphore::release() {
    std::lock_guard<std::mutex> lock(semMutex);
    ++permits;
    semCv.notify_one();
}

void Barrier::arrive_and_wait() {
    static std::mutex global_mutex;
    static std::condition_variable global_cv;
    static int waiting = 0;
    static int generation = 0;
    
    std::unique_lock<std::mutex> lock(global_mutex);
    
    int my_gen = generation;
    waiting++;
    
    if (waiting == totalThreads) {
        waiting = 0;
        generation++;
        global_cv.notify_all();
    } else {
        global_cv.wait(lock, [&]() { 
            return generation != my_gen; 
        });
    }
}
