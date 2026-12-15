include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/c502cb4da473fc2596097cd49317690171900688.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(gpxpp_tests
        test_common.cpp
)

target_link_libraries(gpxpp_tests PRIVATE gpxpp::gpxpp GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(gpxpp_tests)

target_compile_definitions(gpxpp_tests PRIVATE DATA_DIR="${PROJECT_SOURCE_DIR}/data/")