cmake_minimum_required(VERSION 3.13)

project(lab06 VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_FLAGS_DEBUG_INIT "-g3")
set(CMAKE_CXX_FLAGS_RELEASE_INIT "-O3 -Wall")

find_package(GTest REQUIRED)

file(GLOB_RECURSE MAIN_SOURCES "src/*.cxx")
list(REMOVE_ITEM MAIN_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cxx" "${CMAKE_CURRENT_SOURCE_DIR}/src/params.cxx")

add_executable(${PROJECT_NAME} ${MAIN_SOURCES} "src/main.cxx")
add_executable(${PROJECT_NAME}_params ${MAIN_SOURCES} "src/params.cxx")

target_include_directories(${PROJECT_NAME} PRIVATE
    inc/
)

target_include_directories(${PROJECT_NAME}_params PRIVATE
    inc/
)

enable_testing()

file(GLOB_RECURSE TEST_SOURCES "tests/*.cxx")

if(TEST_SOURCES)
    add_executable(${PROJECT_NAME}_tests ${TEST_SOURCES})
    
    target_include_directories(${PROJECT_NAME}_tests PRIVATE
        inc/
    )
    
	target_sources(${PROJECT_NAME}_tests PRIVATE ${MAIN_SOURCES})
    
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
