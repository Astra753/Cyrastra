cmake_minimum_required(VERSION 3.25)

project(Cyrastra LANGUAGES CXX)

include(CTest)

option(CYRASTRA_BUILD_TESTS "Build Cyrastra unit tests" ON)
option(CYRASTRA_ENABLE_LLVM_LINK_SMOKE "Build the LLVM C++ API integration smoke test" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

function(cyrastra_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /Zc:__cplusplus)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion)
    endif()
endfunction()

add_library(cyrastra_support STATIC
    src/support/version.cpp
    src/source/source_file.cpp
    src/source/source_manager.cpp
    src/diagnostics/diagnostic_engine.cpp
    src/compiler/compilation_session.cpp
    src/compiler/frontend_invocation.cpp
    src/names/name_table.cpp
)
target_include_directories(cyrastra_support PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
)
target_compile_features(cyrastra_support PUBLIC cxx_std_20)
cyrastra_enable_warnings(cyrastra_support)

add_executable(cyrastra src/driver/main.cpp)
target_link_libraries(cyrastra PRIVATE cyrastra_support)
target_compile_features(cyrastra PRIVATE cxx_std_20)
cyrastra_enable_warnings(cyrastra)

if(CYRASTRA_BUILD_TESTS AND BUILD_TESTING)
    add_test(NAME cyrastra.driver.help COMMAND cyrastra --help)
    set_tests_properties(cyrastra.driver.help PROPERTIES
        LABELS "cli"
        PASS_REGULAR_EXPRESSION "Source compilation is not implemented yet"
    )

    add_test(NAME cyrastra.driver.rejects_extra_arguments
        COMMAND ${CMAKE_COMMAND}
            "-DPROGRAM=$<TARGET_FILE:cyrastra>"
            "-DARG1=--version"
            "-DARG2=unexpected"
            -P "${PROJECT_SOURCE_DIR}/tests/cmake/expect_cli_failure.cmake"
    )
    set_tests_properties(cyrastra.driver.rejects_extra_arguments PROPERTIES
        LABELS "cli"
    )
endif()

# The user-facing compiler binary lives in build/. CMake metadata, object files,
# fetched dependencies and test executables remain under .cyrastra/dev-build/.
set(CYRASTRA_EXECUTABLE_DIR "${PROJECT_SOURCE_DIR}/build")
set_target_properties(cyrastra PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CYRASTRA_EXECUTABLE_DIR}")
foreach(config DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
    set_target_properties(cyrastra PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY_${config} "${CYRASTRA_EXECUTABLE_DIR}"
    )
endforeach()

if(CYRASTRA_BUILD_TESTS AND BUILD_TESTING)
    include(FetchContent)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/releases/download/v1.15.2/googletest-1.15.2.tar.gz
        URL_HASH SHA256=7b42b4d6ed48810c5362c265a17faebe90dc2373c885e5216439d37927f02926
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(googletest)

    add_executable(cyrastra_unit_tests
        tests/unit/version_test.cpp
        tests/unit/source_manager_test.cpp
        tests/unit/diagnostic_engine_test.cpp
        tests/unit/compilation_session_test.cpp
        tests/unit/frontend_invocation_test.cpp
        tests/unit/frontend_session_integration_test.cpp
        tests/unit/arena_test.cpp
        tests/unit/name_table_test.cpp
        tests/unit/strong_id_test.cpp
        tests/unit/ast_context_test.cpp
    )
    target_link_libraries(cyrastra_unit_tests PRIVATE cyrastra_support GTest::gtest_main)
    target_compile_features(cyrastra_unit_tests PRIVATE cxx_std_20)
    cyrastra_enable_warnings(cyrastra_unit_tests)

    include(GoogleTest)
    gtest_discover_tests(cyrastra_unit_tests
        PROPERTIES LABELS "unit"
    )
endif()

if(CYRASTRA_ENABLE_LLVM_LINK_SMOKE)
    # LLVM 23.1.7 exports LLVMSupport with a ZLIB::ZLIB link dependency.
    find_package(ZLIB REQUIRED)
    find_package(zstd CONFIG REQUIRED)

    # LLVM 23.1.7's exported LLVMSupport target refers to this static target
    # name. vcpkg's zstd package exposes zstd::libzstd instead, so bridge the
    # package naming difference without changing LLVM or vendoring a library.
    if(NOT TARGET zstd::libzstd_static)
        if(NOT TARGET zstd::libzstd)
            message(FATAL_ERROR "zstd package did not export zstd::libzstd")
        endif()
        add_library(zstd::libzstd_static INTERFACE IMPORTED)
        set_property(TARGET zstd::libzstd_static PROPERTY
            INTERFACE_LINK_LIBRARIES zstd::libzstd
        )
    endif()

    find_package(LLVM 23.1.7 EXACT REQUIRED CONFIG)
    message(STATUS "Cyrastra LLVM C++ API integration smoke enabled")
    message(STATUS "LLVM CMake package: ${LLVM_DIR}")

    if(NOT TARGET LLVMCore OR NOT TARGET LLVMSupport)
        message(FATAL_ERROR "LLVM CMake package did not export LLVMCore and LLVMSupport targets")
    endif()

    add_executable(cyrastra_llvm_link_smoke tests/toolchain/llvm-cpp/link-smoke.cpp)
    target_include_directories(cyrastra_llvm_link_smoke SYSTEM PRIVATE ${LLVM_INCLUDE_DIRS})
    separate_arguments(CYRASTRA_LLVM_DEFINITIONS NATIVE_COMMAND "${LLVM_DEFINITIONS}")
    target_compile_options(cyrastra_llvm_link_smoke PRIVATE ${CYRASTRA_LLVM_DEFINITIONS})
    target_link_libraries(cyrastra_llvm_link_smoke PRIVATE LLVMCore LLVMSupport)
    target_compile_features(cyrastra_llvm_link_smoke PRIVATE cxx_std_20)
    cyrastra_enable_warnings(cyrastra_llvm_link_smoke)

    if(BUILD_TESTING)
        add_test(NAME cyrastra.llvm-cpp-link-smoke COMMAND cyrastra_llvm_link_smoke)
        set_tests_properties(cyrastra.llvm-cpp-link-smoke PROPERTIES
            LABELS "toolchain;llvm-link"
        )
    endif()
endif()
