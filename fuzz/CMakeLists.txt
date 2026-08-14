cmake_minimum_required(VERSION 3.14)
project(p101_transition_fuzz C)

if(NOT CMAKE_C_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR "Fuzzing needs clang with libFuzzer")
endif()

set(P101_FUZZ_FLAGS -fsanitize=fuzzer,address,undefined -g -O1)
add_executable(fuzz fuzz_transition.c ../src/transition.c)
target_include_directories(fuzz PRIVATE ../include)
target_compile_options(fuzz PRIVATE ${P101_FUZZ_FLAGS})
target_link_options(fuzz PRIVATE ${P101_FUZZ_FLAGS})
