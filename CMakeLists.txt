cmake_minimum_required(VERSION 3.10)
project(lab5)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror=maybe-uninitialized")

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.15.0          
  TLS_VERIFY     false
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include_directories(${PROJECT_SOURCE_DIR}/include)

add_executable(lab5 
    src/main.cpp
    src/FixedMemoryResource.cpp
    src/DoublyLinkedList.cpp
)

enable_testing()

add_executable(runTests
    tests/tests.cpp
    src/FixedMemoryResource.cpp
    src/DoublyLinkedList.cpp
)

target_link_libraries(runTests
    PRIVATE
        gtest_main
        gtest
)

add_test(NAME lab05_tests COMMAND tests)