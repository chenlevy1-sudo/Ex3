cmake_minimum_required(VERSION 3.28)
project(untitled1 C)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_C_STANDARD 99)

add_executable(untitled1 tweets_generator.c linked_list.c markov_chain.c)
