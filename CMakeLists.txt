cmake_minimum_required(VERSION 3.15)

project(BankSystem VERSION 1.0.0 LANGUAGES CXX)

# 設定 C++ 標準 (C++17 為基準，符合 Modern C++ 需求)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 為了確保 "Correct Modern C++"，開啟編譯器警告
if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# --------------------------------------------------------
# 1. 建立核心函式庫 (BankLib)
# --------------------------------------------------------
# 包含 include 目錄下的標頭檔與 src 目錄下的實作檔
file(GLOB_RECURSE SOURCES "src/*.cpp")
file(GLOB_RECURSE HEADERS "include/*.hpp")

add_library(BankLib ${SOURCES} ${HEADERS})

# 設定 include 目錄為公開，這樣連結此庫的目標都能找到標頭檔
target_include_directories(BankLib PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# --------------------------------------------------------
# 2. 建立執行檔 (BankApp)
# --------------------------------------------------------
add_executable(BankApp app/main.cpp)

# 連結核心函式庫
target_link_libraries(BankApp PRIVATE BankLib)
