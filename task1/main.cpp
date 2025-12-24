#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <string>
#include <mutex>
#include "prim_sync.h"
#include "race_tasks.h"

using namespace std;
using namespace std::chrono;

const int kNumThreads = 4;

template<typename WorkFunc, typename SyncType>
void run_benchmark(const string& benchmarkName, WorkFunc work, SyncType& sync) {
    cout << " Запуск: " << benchmarkName << " ... " << flush;

    string sharedTextBuffer;
    sharedTextBuffer.reserve(kNumThreads * kIterationsPerThread);

    auto tStart = high_resolution_clock::now();

    vector<thread> workerThreads;
    workerThreads.reserve(kNumThreads);
    for (int threadIndex = 0; threadIndex < kNumThreads; ++threadIndex) {
        workerThreads.emplace_back(work, ref(sharedTextBuffer), ref(sync));
    }

    for (auto& th : workerThreads) {
        th.join();
    }

    auto tEnd = high_resolution_clock::now();
    auto elapsedUs = duration_cast<microseconds>(tEnd - tStart).count();

    if (sharedTextBuffer.size() != (size_t)(kNumThreads * kIterationsPerThread)) {
        cout << "[ОШИБКА РАЗМЕРА] ";
    }

    cout << "Время: " << elapsedUs << " мкс" << endl;
}

void run_benchmark_barrier(const string& benchmarkName, Barrier& barrier) {
    cout << " Запуск: " << benchmarkName << " ... " << flush;

    auto tStart = high_resolution_clock::now();

    vector<thread> workerThreads;
    workerThreads.reserve(kNumThreads);
    for (int threadIndex = 0; threadIndex < kNumThreads; ++threadIndex) {
        workerThreads.emplace_back(race_with_barrier, ref(barrier), kIterationsPerThread);
    }

    for (auto& th : workerThreads) {
        th.join();
    }

    auto tEnd = high_resolution_clock::now();
    auto elapsedUs = duration_cast<microseconds>(tEnd - tStart).count();

    cout << "Время: " << elapsedUs << " мкс" << endl;
}

int main() {
    cout << "Число потоков: " << kNumThreads
         << ", Итераций на поток: " << kIterationsPerThread << "\n\n";

    {
        std::mutex stdMutex;
        run_benchmark("std::mutex", race_with_mutex, stdMutex);
    }

    {
        SpinLock spinLock;
        run_benchmark("SpinLock", race_with_spinlock, spinLock);
    }

    {
        SpinWaitMutex spinWaitMutex;
        run_benchmark("SpinWaitMutex", race_with_spinwait_mutex, spinWaitMutex);
    }

    {
        Monitor monitor;
        run_benchmark("Monitor", race_with_monitor, monitor);
    }

    {
        CountingSemaphore semaphore(1);
        run_benchmark("CountingSemaphore", race_with_counting_semaphore, semaphore);
    }

    {
        Barrier barrier(kNumThreads);
        run_benchmark_barrier("Barrier", barrier);
    }

    return 0;
}
