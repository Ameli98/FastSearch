cmake_minimum_required(VERSION 3.10)
project(FastSearch)

# 要求使用 C++ 17 標準 (因為我們需要 std::filesystem)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 找出多執行緒需要的庫 (pthread)
find_package(Threads REQUIRED)

add_executable(FastSearch main.cpp)

# 將程式與多執行緒庫連結
target_link_libraries(FastSearch Threads::Threads)