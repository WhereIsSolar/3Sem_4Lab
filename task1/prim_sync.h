#pragma once

#include <atomic>
#include <mutex>
#include <condition_variable>

class SpinWait {
    int spinCounter = 0;
public:
    void spin_once();
    void reset();
};

class SpinLock {
    std::atomic<bool> isLockedFlag{false};
public:
    void lock();
    void unlock();
};

class SpinWaitMutex {
    std::atomic<bool> isLockedFlag{false};
    SpinWait spinWaiter;
public:
    void lock();
    void unlock();
};

struct Monitor {
    std::mutex monitorMutex;
    std::condition_variable monitorCv;
    bool isReady = true;
    void enter();
    void exit();
};

class CountingSemaphore {
    std::mutex semMutex;
    std::condition_variable semCv;
    unsigned int permits;
public:
    explicit CountingSemaphore(unsigned int initial = 1);
    void acquire();
    void release();
};

class Barrier {
    std::atomic<int> arrivedCount{0};
    std::atomic<int> generation{0};
    const int totalThreads;
public:
    explicit Barrier(int count) : totalThreads(count) {}
    void arrive_and_wait();
};
