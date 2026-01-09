cmake_minimum_required(VERSION 3.10)
project(FastSearch)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

# 定義第一個執行檔：多執行緒版
add_executable(FastSearch main.cpp)
target_link_libraries(FastSearch Threads::Threads)

# 定義第二個執行檔：單執行緒版
# 假設你的單執行緒代碼放在 single.cpp
add_executable(TestSingle single.cpp)

# 如果你未來把標頭檔移到獨立資料夾（如 include/），才需要加下面這行
# target_include_directories(FastSearch PUBLIC ${CMAKE_CURRENT_SOURCE_SET})