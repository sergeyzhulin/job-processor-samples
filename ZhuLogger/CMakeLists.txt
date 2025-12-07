cmake_minimum_required(VERSION 3.10)

project(ZhuLogger CXX)

if (MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Public headers are in include/
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# ---------------------------
# Logger library
# ---------------------------
add_library(zhu_logger
    src/Logger.cpp
    src/SinkProcessingPolicies.cpp
    src/ConsoleSink.cpp
    src/FileSink.cpp
)

target_include_directories(zhu_logger
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# For this build configuration, allow sinks to throw so that
# tests in tests.cpp can exercise the sink policies. In a
# production build this definition can be removed.
target_compile_definitions(zhu_logger
    PUBLIC LOG_ALLOW_SINK_EXCEPTIONS=1
)

# ---------------------------
# Single executable with main + tests
# ---------------------------
add_executable(logger_app
        TestLogger.cpp
    	src/tests/UnitTests.cpp
)

target_link_libraries(logger_app PRIVATE zhu_logger)
