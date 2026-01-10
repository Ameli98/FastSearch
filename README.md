# FastSearch: Multi-threaded Pattern Finder

A high-performance C++ command-line tool designed for searching text patterns within directory trees. This project demonstrates core systems programming concepts, including **thread synchronization**, **RAII**, and **performance benchmarking**.

## 🚀 Key Features
* **Parallel Processing**: Implements a Producer-Consumer model using `std::thread` to utilize multi-core CPU capabilities.
* **Thread Safety**: Ensures data integrity using `std::mutex` and `std::lock_guard` for shared resource access.
* **Efficient Synchronization**: Uses `std::condition_variable` to manage worker thread states, preventing high CPU usage from busy-waiting.
* **Modern C++**: Leverages C++17 features like `std::filesystem` for robust cross-platform directory traversal.
* **Resource Management**: Custom `Timer.h` utility using RAII for precise execution timing.

## Design Overview
FastSearch uses a producer–consumer architecture.
The producer traverses the directory tree and pushes file paths into a shared queue,
while multiple consumer threads read files and perform pattern matching.


---

## 📊 Performance Benchmarking

To evaluate the efficiency of multi-threading in I/O-bound tasks, I conducted a performance comparison between the single-threaded baseline and the multi-threaded implementation.

### Test Environment
* **Dataset**: 128 `.txt` files.
* **File Content**: 216 lines per file.
* **Hardware**: [Your CPU Name, e.g., 10-core Apple M2]

### Results
| Implementation | Execution Time |
| :--- | :--- |
| **Single-threaded** | **51 ms** |
| **Multi-threaded (10 threads)** | **60 ms** |

### 🔍 Performance Analysis
In this specific scenario, the **Single-threaded** version was slightly faster than the Multi-threaded version. This outcome provides a great case study on software overhead:

1.  **Management Overhead**: The time required to spawn and initialize 10 threads, combined with the OS scheduling overhead, outweighed the parallel processing gains for a relatively small dataset (total ~27,648 lines).
2.  **Lock Contention**: Because each file is processed extremely quickly, worker threads frequently competed for the `std::mutex` to access the file queue, leading to brief periods of serialization.
3.  **I/O Bottleneck**: Text searching is an **I/O-bound** task. For 128 small files, the OS disk cache and file system metadata operations become the primary bottleneck, leaving little room for CPU-based parallelization to shine.

---

## 🛠 Project Structure
* `main.cpp`: Multi-threaded implementation with `std::condition_variable`.
* `single.cpp`: Single-threaded baseline for benchmarking.
* `Timer.h`: RAII-based timing utility.
* `CMakeLists.txt`: Modular build system.

## 🔨 How to Build
1. Create a build directory: `mkdir build && cd build`
2. Generate build files: `cmake ..`
3. Compile: `cmake --build .`
4. Run:
   ```bash
   # Multi-threaded
   ./FastSearch /path/to/search "keyword"
   
   # Single-threaded
   ./TestSingle /path/to/search "keyword"