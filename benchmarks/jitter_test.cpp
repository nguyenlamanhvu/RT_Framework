#include <RTScheduler/Scheduler.hpp>
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <sys/mman.h>
#include <pthread.h>
#include <sched.h>

void setRealTimePriority() {
    struct sched_param param;
    param.sched_priority = 99;
    
    if (sched_setscheduler(0, SCHED_FIFO, &param) == -1) {
        std::cerr << "Warning: Failed to set SCHED_FIFO. Try running with 'sudo'." << std::endl;
    } else {
        std::cout << "Successfully set SCHED_FIFO priority 99." << std::endl;
    }
}

void pinThread(int cpu) {
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(cpu, &cpuset);
    pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &cpuset);
}

int main(int argc, char** argv) {
    int target_cpu = (argc > 1) ? std::stoi(argv[1]) : 2;
    std::string filename = (argc > 2) ? argv[2] : "jitter_data.txt";
    const int iterations = (argc > 3) ? std::stoi(argv[3]) : 10000;

    // 1. Lock memory to prevent paging
    if (mlockall(MCL_CURRENT | MCL_FUTURE) == -1) {
        perror("mlockall failed");
    }

    // 2. Attempt to set real-time priority (requires root privileges)
    setRealTimePriority();

    // 3. Lock CPU to minimize scheduling jitter
    pinThread(target_cpu);

    const int freq = 500;
    
    Scheduler sched(freq);
    std::vector<int64_t> jitters;
    jitters.reserve(iterations);

    std::cout << "Benchmarking 500Hz on CPU " << target_cpu << "..." << std::endl;
    std::cout << "Saving results to: " << filename << std::endl;
    
    std::cout << "Warming up..." << std::endl;
    sched.run(100, [](int64_t) {});

    sched.run(iterations, [&](int64_t jitter_ns) {
        jitters.push_back(jitter_ns);
    });

    // --- Export data to file --- ---
    std::ofstream outfile(filename);
    if (outfile.is_open()) {
        for (const auto& j : jitters) {
            outfile << j << "\n";
        }
        outfile.close();
        std::cout << "Data exported successfully." << std::endl;
    } else {
        std::cerr << "Error: Could not open file " << filename << " for writing." << std::endl;
    }

    munlockall();
    return 0;
}