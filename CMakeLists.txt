cmake_minimum_required(VERSION 3.10)
project(GedcomParser VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options
option(BUILD_TEST_SAMPLES "Build sample run target" ON)

# Sources
set(SRC_FILES
    main.cpp
    src/GedcomParser.cpp
    src/GedcomWriter.cpp
)

add_executable(gedcom_parser ${SRC_FILES})
target_include_directories(gedcom_parser PRIVATE ${CMAKE_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(gedcom_parser PRIVATE /W4 /permissive-)
else()
    target_compile_options(gedcom_parser PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(BUILD_TEST_SAMPLES)
    # Add a convenience target that runs the binary on the two sample files
    add_custom_target(run_samples
        COMMAND gedcom_parser ${CMAKE_SOURCE_DIR}/tests/sample_555.ged
        COMMAND gedcom_parser ${CMAKE_SOURCE_DIR}/tests/sample_551.ged
        DEPENDS gedcom_parser
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        COMMENT "Run gedcom_parser on sample files"
    )
endif()

install(TARGETS gedcom_parser RUNTIME DESTINATION bin)
