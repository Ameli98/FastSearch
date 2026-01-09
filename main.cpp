#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <thread>
#include <mutex>
#include <queue>
#include <vector>
#include <condition_variable>
#include "Timer.h"

namespace fs = std::filesystem;

std::mutex mtx;
std::condition_variable cv;
std::queue<fs::path> file_queue;
bool done = false;

void SearchFile (const std::string key) {
    fs::path file;
    while (true) {

        {
            std::unique_lock<std::mutex> lock(mtx);
            cv.wait(lock, [] { return !file_queue.empty() || done; });
            if (file_queue.empty() && done) break;
            file = file_queue.front();
            file_queue.pop();
        }

        std::ifstream infile(file);
        if (!infile.is_open()) {
            {
                std::lock_guard<std::mutex> lock(mtx);
                std::cerr << "Failed to open file: " << file << std::endl;
                continue;
            }
        }
        std::string line;
        size_t line_number = 1;

        while (std::getline(infile, line)) {
            if (line.find(key) != std::string::npos) {
               {
                    std::lock_guard<std::mutex> lock(mtx);
                    std::cout << "[Thread " << std::this_thread::get_id() << "] Found in file: " << file << " at line " << line_number << ": " << line << std::endl;
               }
            }
            line_number++;
        }
    }
}

int main (int argc, char* argv[]) {
    Timer timer;
    fs::path search_path;
    std::string key;
    std::vector<std::thread> threads;

    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " [path] [key]" << std::endl;
        return 1;
    }

    search_path = argv[1];
    key = argv[2];
    if (!fs::exists(search_path)) {
        std::cerr << "Path does not exist: " << search_path << std::endl;
        return 1;
    }

    unsigned int num_threads = std::thread::hardware_concurrency();
    std::cout << num_threads << " threads will be used." << std::endl;
    for (unsigned int i = 0; i < num_threads; i++) {
        threads.emplace_back(SearchFile, key);
    }

    for (auto& entry : fs::recursive_directory_iterator(search_path, fs::directory_options::skip_permission_denied)) {
        if (!fs::is_regular_file(entry) || entry.path().extension() != ".txt") continue;
        {
            std::lock_guard<std::mutex>lock(mtx);
            file_queue.push(entry.path());
        }
        cv.notify_one();
    }

    {
        std::lock_guard<std::mutex>lock(mtx);
        done = true;
        cv.notify_all();
    }

    for (auto& t : threads) {
        t.join();
    }
        return 0;
    
}