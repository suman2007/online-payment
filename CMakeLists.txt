cmake_minimum_required(VERSION 3.16)
project(OnlinePayment LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_executable(payment
    src/main.cpp
    src/Payment.cpp
    src/CardPayment.cpp
    src/UpiPayment.cpp
    src/NetBankingPayment.cpp
    src/PaymentLog.cpp
    src/PaymentService.cpp
    src/Utils.cpp
)

target_include_directories(payment PRIVATE include)
target_compile_options(payment PRIVATE -Wall -Wextra -pedantic)
target_link_libraries(payment PRIVATE Threads::Threads)
