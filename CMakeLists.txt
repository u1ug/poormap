cmake_minimum_required(VERSION 4.0)
project(poormap C)

set(CMAKE_C_STANDARD 11)

add_executable(poormap main.c)

add_library(poormap_lib src/hashmap.c src/linked_list.c)
target_include_directories(poormap_lib PUBLIC include PRIVATE src)
target_link_libraries(poormap poormap_lib)
