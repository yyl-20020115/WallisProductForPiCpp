cmake_minimum_required(VERSION 3.12.2)

project(WallisProduct
  VERSION 1.0.0
  LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

find_package(GMP REQUIRED)

add_executable(WallisProduct WallisProduct.cpp)
target_link_libraries(WallisProduct PRIVATE GMP::libgmp)
