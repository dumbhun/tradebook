
cmake_minimum_required(VERSION 3.16)

project(TradeBook)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(tradebook_lib
    src/Order.cpp
    src/OrderBook.cpp
)

target_include_directories(tradebook_lib PUBLIC include)

add_executable(tradebook
    src/main.cpp
)

target_link_libraries(tradebook PRIVATE tradebook_lib)

enable_testing()

add_executable(tradebook_tests
    tests/test_orderbook.cpp
)

target_link_libraries(tradebook_tests PRIVATE tradebook_lib)

add_test(NAME TradeBookTests COMMAND tradebook_tests)
add_executable(tradebook_benchmark
    benchmarks/benchmark.cpp
)

target_link_libraries(tradebook_benchmark
    PRIVATE tradebook_lib
)