cmake_minimum_required(VERSION 3.16)
project(MovieRecommendationEngine CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Core library target
add_library(recommendation_engine
    src/Movie.cpp
    src/RecommendationSystem.cpp
    src/RecommendationSystemLoader.cpp
    src/User.cpp
    src/UsersLoader.cpp
)

target_include_directories(recommendation_engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Register all unit and comparison test targets
enable_testing()

set(TEST_SOURCES
    tests/Test_1.cpp
    tests/Test_2.cpp
    tests/Test_3.cpp
    tests/Test_4.cpp
    tests/TestComparison_1.cpp
    tests/TestComparison_2.cpp
    tests/TestComparison_3.cpp
    tests/TestComparison_4.cpp
    tests/TestComparison_8.cpp
)

foreach(TEST_SRC ${TEST_SOURCES})
    get_filename_component(TEST_NAME ${TEST_SRC} NAME_WE)
    add_executable(${TEST_NAME} ${TEST_SRC})
    target_link_libraries(${TEST_NAME} PRIVATE recommendation_engine)
    target_compile_definitions(${TEST_NAME} PRIVATE
        TEST_FIXTURES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/"
    )
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
endforeach()