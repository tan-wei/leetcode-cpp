cmake_minimum_required(VERSION 4.5 FATAL_ERROR)

project(
  leetcode-cpp
  VERSION 0.0.1
  DESCRIPTION "My Leetcode Solution in C++"
  HOMEPAGE_URL https://github.com/tan-wei/leetcode-cpp
  LANGUAGES CXX
)

include(cmake/defaults.cmake)
include(CTest)

# Ensure tests are built by default so files under src/solution/ are compiled
# unless the user explicitly disables BUILD_TESTING in the cache.
if(NOT DEFINED BUILD_TESTING)
  set(BUILD_TESTING ON CACHE BOOL "Build tests" FORCE)
endif()

# Find CURL provided by Conan or system
find_package(CURL REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_library(warnings INTERFACE)
set_target_warnings(warnings)

add_library(options INTERFACE)
target_compile_features(options INTERFACE cxx_std_23)
enable_sanitizers(options)
enable_hardenings(options)

add_library(coverage INTERFACE)
enable_coverage(coverage)

# Top-level executable (from CMakeLists-ref.txt)
add_executable(leetcode_cpp src/main.cpp src/fetcher.cpp)
target_include_directories(leetcode_cpp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(MSVC)
  target_compile_definitions(leetcode_cpp PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
target_link_libraries(
  leetcode_cpp
  PRIVATE CURL::libcurl nlohmann_json::nlohmann_json warnings options
)

# Add a convenient run target so callers can invoke `cmake --build --target
# run_leetcode_cpp`
if(TARGET leetcode_cpp)
  add_custom_target(
    run_leetcode_cpp
    COMMAND ${CMAKE_COMMAND} -E echo "Running leetcode_cpp..."
    COMMAND $<TARGET_FILE:leetcode_cpp>
    DEPENDS leetcode_cpp
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
  )
endif()

# put unit tests that run on your pc here
if(NOT CMAKE_CROSSCOMPILING AND BUILD_TESTING)
  # One executable per solution.
  #
  # Every solution file declares its own `class Solution` whose members are
  # defined inside the class, i.e. they are implicitly `inline` and therefore
  # emitted as weak symbols. Linking several solutions into a single executable
  # makes the linker keep only the first definition of a duplicated member name
  # (e.g. `Solution::removeDuplicates` in s0026 and s0080, `Solution::isMatch`
  # in s0010 and s0044), so the "winning" test silently runs another problem's
  # implementation. That only shows up in -O0 builds, where the call is not
  # inlined, which is why Debug and Release disagreed.
  #
  # Compiling each solution into its own executable keeps every `Solution` in a
  # separate link unit, which is also how LeetCode builds a submission, so the
  # problem cannot occur regardless of how member functions are named.
  enable_testing()
  file(
    GLOB_RECURSE SOLUTION_SRC
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/solution/*.cpp"
  )
  if(SOLUTION_SRC)
    # Ensure GTest is available (from Conan or system)
    find_package(GTest REQUIRED)
    include(GoogleTest)

    # Bound concurrent link + POST_BUILD test-discovery launches under Ninja so
    # full rebuilds scale to hundreds/thousands of solutions without flooding
    # macOS syspolicyd or Windows Defender, while .cpp compilation still uses
    # all CPU cores.
    set_property(GLOBAL PROPERTY JOB_POOLS link_pool=4)
    set(CMAKE_JOB_POOL_LINK link_pool)

    set(gtest_discovery_timeout 60)
    if(
      DEFINED ENV{GTEST_DISCOVERY_TIMEOUT}
      AND NOT "$ENV{GTEST_DISCOVERY_TIMEOUT}" STREQUAL ""
    )
      set(gtest_discovery_timeout "$ENV{GTEST_DISCOVERY_TIMEOUT}")
    endif()
    if(NOT gtest_discovery_timeout MATCHES "^[1-9][0-9]*$")
      message(FATAL_ERROR "GTEST_DISCOVERY_TIMEOUT must be a positive integer")
    endif()

    foreach(solution_source IN LISTS SOLUTION_SRC)
      get_filename_component(solution_name "${solution_source}" NAME_WE)
      if(NOT solution_name MATCHES "^(s[0-9]+)_")
        continue()
      endif()
      set(solution_target "leetcode_test_${CMAKE_MATCH_1}")
      add_executable(${solution_target} "${solution_source}")
      target_include_directories(
        ${solution_target}
        PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
      )
      target_compile_definitions(${solution_target} PRIVATE ENABLE_GTEST=1)
      target_link_libraries(
        ${solution_target}
        PRIVATE GTest::gmock_main options coverage
      )
      # Register every GoogleTest case as its own CTest test. POST_BUILD runs
      # discovery in parallel right after each rebuilt target links, keeping
      # `ctest --show-only` (used by neotest-ctest) instant.
      gtest_discover_tests(
        ${solution_target}
        DISCOVERY_TIMEOUT "${gtest_discovery_timeout}"
        DISCOVERY_MODE POST_BUILD
      )
    endforeach()
  else()
    message(WARNING "No solution sources found in src/solution; skipping tests")
  endif()

  # Optional: build and run a single solution via -DSOLUTION=<filename without
  # .cpp>
  set(
    SOLUTION
    ""
    CACHE STRING
    "Solution file basename in src/solution (e.g. s0001_two_sum)"
  )
  if(SOLUTION)
    set(SOLUTION_SRC "${CMAKE_CURRENT_SOURCE_DIR}/src/solution/${SOLUTION}.cpp")
    if(EXISTS ${SOLUTION_SRC})
      add_executable(
        run_solution_exec
        ${SOLUTION_SRC}
        ${CMAKE_CURRENT_SOURCE_DIR}/src/runner.cpp
      )
      target_include_directories(
        run_solution_exec
        PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
      )
      add_custom_target(
        run_solution
        COMMAND $<TARGET_FILE:run_solution_exec>
        DEPENDS run_solution_exec
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
      )
    else()
      message(
        WARNING
        "SOLUTION ${SOLUTION_SRC} not found; run_solution target will not be created"
      )
    endif()
  endif()
endif()
