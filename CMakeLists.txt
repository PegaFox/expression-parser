cmake_minimum_required(VERSION 3.7...3.30)

set(CMAKE_CXX_STANDARD 20)

project(expression-parser)

add_library(expression-parser STATIC
  expression.cpp
)
