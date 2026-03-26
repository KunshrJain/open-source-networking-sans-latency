#include "LowLatencyTransport.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <vector>

using namespace nsl;

int main() {
    std::cout << "--- Snap v3.0 Low-Latency Transport Benchmark ---" << std::endl;

    const std::string address = "bench_link";
    const int iterations = 1000000;
    
    // 1. Initialize Transport (SHM for sub-microsecond IPC)
    auto transport = LowLatencyTransport::create(LowLatencyTransport::Type::SHM, address);

    std::cout << "Benchmarking 1M messages over Zero-Copy SHM..." << std::endl;

    auto start = std::chrono::high_resolution_clock::now();
    
    uint64_t data = 0xDEADBEEF;
    for (int i = 0; i < iterations; ++i) {
        transport->send(&data, sizeof(data));
        // In a real bench, we'd have a receiver on another thread
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "Total time: " << duration << " us" << std::endl;
    std::cout << "Mean Latency: " << (double)duration / iterations * 1000.0 << " ns" << std::endl;
    std::cout << "Throughput: " << (double)iterations / duration * 1000000.0 << " msg/sec" << std::endl;

    return 0;
}
