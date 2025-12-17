cmake_minimum_required(VERSION 3.13)

project(lab04 VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_FLAGS_DEBUG_INIT "-g3")
set(CMAKE_CXX_FLAGS_RELEASE_INIT "-O3 -Wall")

find_package(GTest REQUIRED)

file(GLOB_RECURSE MAIN_SOURCES "src/*.cxx")

add_executable(${PROJECT_NAME} ${MAIN_SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    inc/
)

enable_testing()

file(GLOB_RECURSE TEST_SOURCES "tests/*.cxx")

if(TEST_SOURCES)
    add_executable(${PROJECT_NAME}_tests ${TEST_SOURCES})
    
    target_include_directories(${PROJECT_NAME}_tests PRIVATE
        inc/
    )
    
    file(GLOB LIB_SOURCES "src/*.cxx")
    file(GLOB MAIN_FILE "src/main.cxx")
    list(REMOVE_ITEM LIB_SOURCES ${MAIN_FILE})
    
    target_sources(${PROJECT_NAME}_tests PRIVATE ${LIB_SOURCES})
    
    target_link_libraries(${PROJECT_NAME}_tests 
        PRIVATE 
        GTest::gtest_main
    )

    target_compile_options(${PROJECT_NAME}_tests PRIVATE --coverage)
    target_link_libraries(${PROJECT_NAME}_tests PRIVATE --coverage)
    
    add_test(
        NAME ${PROJECT_NAME}_tests
        COMMAND ${PROJECT_NAME}_tests
    )
endif()
