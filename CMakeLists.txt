cmake_minimum_required(VERSION 3.16)
project(poos_pt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED)

add_executable(poos_pt
    src/main.cpp
    src/auth.cpp
    src/storage.cpp
    src/sales_service.cpp
    src/input.cpp
)

target_include_directories(poos_pt PRIVATE include)
target_link_libraries(poos_pt PRIVATE OpenSSL::Crypto)