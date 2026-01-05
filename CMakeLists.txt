cmake_minimum_required(VERSION 4.0)
project(research_connection LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTS "Build tests" ON)

find_package(CURL REQUIRED)

add_library(research_connection_logic
    src/cache.cpp
    src/core.cpp
    src/html_parse.cpp
    src/services.cpp
)
target_include_directories(research_connection_logic PUBLIC include)
target_link_libraries(research_connection_logic PRIVATE CURL::libcurl)

add_executable(research_connection src/main.cpp)
target_link_libraries(research_connection PRIVATE research_connection_logic)

if (BUILD_TESTS)
  find_package(Catch2 3 QUIET)
  if (Catch2_FOUND)
    message(STATUS "Using system Catch2")
  else()
    message(STATUS "Fetching Catch2 from GitHub...")
    include(FetchContent)
    FetchContent_Declare(
      Catch2
      GIT_REPOSITORY https://github.com/catchorg/Catch2.git
      GIT_TAG v3.0.1
    )
    FetchContent_MakeAvailable(Catch2)
  endif()

  add_executable(research_connection_test 
    test/test_html_parse.cpp
    test/test_cache.cpp
  )
  target_link_libraries(research_connection_test PRIVATE 
    Catch2::Catch2WithMain
    research_connection_logic
  )

  include(CTest)
  include(Catch)
  catch_discover_tests(research_connection_test)
endif()
