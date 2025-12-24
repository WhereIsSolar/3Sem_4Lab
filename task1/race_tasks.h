#pragma once
#include <string>
#include <mutex>
#include "prim_sync.h"

using namespace std;

extern const int kIterationsPerThread;

void race_with_mutex(string& buffer, mutex& mtx);
void race_with_spinlock(string& buffer, SpinLock& lock);
void race_with_monitor(string& buffer, Monitor& mon);
void race_with_counting_semaphore(string& buffer, CountingSemaphore& sem);
void race_with_spinwait_mutex(string& buffer, SpinWaitMutex& mtx);
void race_with_barrier(Barrier& barrier, int iterations); 
void race_with_spinwait_mutex(string& buffer, SpinWaitMutex& lock);
void race_with_counting_semaphore(string& buffer, CountingSemaphore& sem);
