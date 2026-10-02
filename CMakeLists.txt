cmake_minimum_required(VERSION 3.16)

project(BoardGameDSL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_TESTS "Compile the custom test suite files" ON)

file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "src/core/*.cpp")

add_library(core_lib STATIC ${CORE_SOURCES})
target_include_directories(core_lib PUBLIC include)

add_executable(cli src/cli/cli_main.cpp)
target_link_libraries(cli PRIVATE core_lib)


if(ENABLE_TESTS)
    message(STATUS "Test compilation is ENABLED.")

    file(GLOB_RECURSE TEST_FILES CONFIGURE_DEPENDS "tests/*.cpp")

    add_executable(run_tests ${TEST_FILES} ${CORE_SOURCES})
    
    target_include_directories(run_tests PRIVATE include tests/include src)

    foreach(source_file IN LISTS TEST_FILES)
        get_filename_component(file_dir "${source_file}" DIRECTORY)
        
        if(file_dir STREQUAL "tests" OR file_dir STREQUAL "tests/include")
            set(category_name "main_runner")
        else()
            get_filename_component(category_name "${file_dir}" NAME)
        endif()

    endforeach()
else()
    message(STATUS "Test compilation is DISABLED. Building production app only.")
endif()
