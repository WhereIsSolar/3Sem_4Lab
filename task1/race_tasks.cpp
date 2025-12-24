#include "race_tasks.h"
#include <string>
#include <random>
#include <thread>
#include <mutex>

extern const int kIterationsPerThread = 10000;

thread_local mt19937 threadRng{ random_device{}() };
thread_local uniform_int_distribution<int> charDist(0, 127);

void race_with_mutex(string& buffer, mutex& mtx)
{
    for (int iter = 0; iter < kIterationsPerThread; ++iter) {
        lock_guard<mutex> guard(mtx);
        buffer += static_cast<char>(charDist(threadRng));
    }
}

void race_with_spinlock(string& buffer, SpinLock& lock)
{
    for (int iter = 0; iter < kIterationsPerThread; ++iter) {
        lock.lock();
        buffer += static_cast<char>(charDist(threadRng));
        lock.unlock();
    }
}

void race_with_monitor(string& buffer, Monitor& mon)
{
    for (int iter = 0; iter < kIterationsPerThread; ++iter) {
        mon.enter();
        buffer += static_cast<char>(charDist(threadRng));
        mon.exit();
    }
}

void race_with_barrier(Barrier& barrier, int iterations) 
{
    for (int i = 0; i < iterations; ++i) {
        barrier.arrive_and_wait();
    }
}

void race_with_spinwait_mutex(string& buffer, SpinWaitMutex& lock)
{
    for (int iter = 0; iter < kIterationsPerThread; ++iter) {
        lock.lock();
        buffer += static_cast<char>(charDist(threadRng));
        lock.unlock();
    }
}

void race_with_counting_semaphore(string& buffer, CountingSemaphore& sem)
{
    for (int iter = 0; iter < kIterationsPerThread; ++iter) {
        sem.acquire();
        buffer += static_cast<char>(charDist(threadRng));
        sem.release();
    }
}
