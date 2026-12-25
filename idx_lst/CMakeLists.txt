cmake_minimum_required(VERSION 3.28)
project(idx_lst CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(idx_lst_core STATIC
    lib/List.cpp
    lib/Index.cpp
)
target_include_directories(idx_lst_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(list_builder     src/list_builder.cpp)
add_executable(index_builder    src/index_builder.cpp)
add_executable(index_search     src/index_search.cpp)
add_executable(deduplicate_list src/deduplicate_list.cpp)

foreach(app list_builder index_builder index_search deduplicate_list)
    target_link_libraries(${app} PRIVATE idx_lst_core)
endforeach()
