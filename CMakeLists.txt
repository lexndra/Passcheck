cmake_minimum_required(VERSION 3.16)

project(PasswordSecuritySystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(PasswordCore STATIC
    src/PasswordSettings.cpp
    src/PasswordGenerator.cpp
    src/PasswordEvaluator.cpp
    src/PasswordRules.cpp
    src/PasswordDictionary.cpp
    src/RecommendationGenerator.cpp
)

target_include_directories(PasswordCore PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(PasswordCore PRIVATE bcrypt)

add_executable(PasswordSecuritySystem
    src/main.cpp
    src/ConsoleMenu.cpp
)

target_link_libraries(PasswordSecuritySystem PRIVATE
    PasswordCore
)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/resources/common_passwords.txt
    ${CMAKE_CURRENT_BINARY_DIR}/common_passwords.txt
    COPYONLY
)

include(CTest)

if(BUILD_TESTING)
    find_package(GTest CONFIG QUIET)

    if(NOT GTest_FOUND)
        include(FetchContent)

        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

        FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.14.0
        )

        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(PasswordTests
        tests/tests.cpp
    )

    target_link_libraries(PasswordTests PRIVATE
        PasswordCore
        GTest::gtest_main
    )

    include(GoogleTest)

    gtest_discover_tests(PasswordTests
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    )
endif()