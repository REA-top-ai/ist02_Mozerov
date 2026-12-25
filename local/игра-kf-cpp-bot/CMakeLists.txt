cmake_minimum_required(VERSION 3.28)
project(kf_bot CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(KF_SDK_SOURCE_DIR "" CACHE PATH "Каталог с исходниками kf.sdk (source/ из SDK ZIP)")

add_executable(kf_bot bot.cpp strategy.cpp)
target_include_directories(kf_bot PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(kf_bot_test test_strategy.cpp strategy.cpp)
target_include_directories(kf_bot_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(KF_SDK_SOURCE_DIR)
    set(KF_SDK_BUILD_TESTS OFF)
    add_subdirectory(${KF_SDK_SOURCE_DIR} kf_sdk_build)
    target_link_libraries(kf_bot PRIVATE kf_sdk)
    target_link_libraries(kf_bot_test PRIVATE kf_sdk)
else()
    find_package(kf.sdk REQUIRED)
    target_link_libraries(kf_bot PRIVATE kf::sdk)
    target_link_libraries(kf_bot_test PRIVATE kf::sdk)
endif()
