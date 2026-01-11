cmake_minimum_required(VERSION 3.10)
project(ImageProcToolkit)

# 設定 C++ 標準
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含標頭檔路徑
include_directories(inc)

# 建立執行檔
add_executable(ImageProcApp 
    src/main.cpp 
    src/ImageProcessor.cpp
)