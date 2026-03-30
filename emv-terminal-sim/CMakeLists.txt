cmake_minimum_required(VERSION 3.16)

project(emv_terminal_sim VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(emv-terminal-sim
    src/main.cpp
    src/log/logger.cpp
    src/output/formatter.cpp
    src/reader/mock_reader.cpp
    src/risk/risk_engine.cpp
    src/transaction/transaction_engine.cpp
)

target_include_directories(emv-terminal-sim
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(emv-terminal-sim PRIVATE /W4)
else()
    target_compile_options(emv-terminal-sim PRIVATE -Wall -Wextra -Wpedantic)
endif()