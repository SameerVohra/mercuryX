cmake_minimum_required(VERSION 3.16)

project(MercuryX LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(mercuryx_core
    src/orders.cpp
    src/trade.cpp
    src/symbolOrderBook.cpp
    src/orderBook.cpp
    src/matchingEngine.cpp
)

target_include_directories(mercuryx_core PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)


enable_testing()
add_executable(order_tests tests/orderTests.cpp)
target_link_libraries(order_tests PRIVATE mercuryx_core)
add_test(NAME order_tests COMMAND order_tests)

add_executable(symbol_book_tests tests/symbolOrderBookTests.cpp)
target_link_libraries(symbol_book_tests PRIVATE mercuryx_core)
add_test(NAME symbol_book_tests COMMAND symbol_book_tests)

add_executable(order_book_tests tests/orderBookTests.cpp)
target_link_libraries(order_book_tests PRIVATE mercuryx_core)
add_test(NAME order_book_tests COMMAND order_book_tests)

add_executable(matching_engine_tests tests/matchingEngineTests.cpp)
target_link_libraries(matching_engine_tests PRIVATE mercuryx_core)
add_test(NAME matching_engine_tests COMMAND matching_engine_tests)

add_executable(exchange_integration_tests
    tests/exchangeIntegrationTests.cpp
)

target_link_libraries(exchange_integration_tests
    PRIVATE mercuryx_core
)

add_test(
    NAME exchange_integration_tests
    COMMAND exchange_integration_tests
)
add_executable(mercuryx src/main.cpp)
target_link_libraries(mercuryx PRIVATE mercuryx_core)
