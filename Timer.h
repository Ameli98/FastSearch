#pragma once
#include <iostream>
#include <chrono>

class Timer {
    public:
        Timer() : start_time(std::chrono::steady_clock::now()) {}

        void reset() {
            start_time =  std::chrono::steady_clock::now();
        }

        double elapsed() const {
            auto end_time = std::chrono::steady_clock::now();
            std::chrono::duration<double> diff = end_time - start_time;
            return diff.count();
        }
        ~Timer() {
            std::cout << "Elapsed time: " << elapsed() << " seconds." << std::endl;
        }
    private:
        std::chrono::steady_clock::time_point start_time;
};