cmake_minimum_required(VERSION 3.21 FATAL_ERROR)

project(
    ad
    VERSION 0.0.1
    DESCRIPTION "Tutorial exercises for Intro AD."
    LANGUAGES CXX)

# Include dependencies via CPM (https://github.com/TheLartians/CPM.cmake)
include(cmake/CPM.cmake)

# PackageProject.cmake will be used to make our target installable
CPMAddPackage("gh:TheLartians/PackageProject.cmake@1.11.2")

# Only do these if this is the main project, and not if it is included through add_subdirectory
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)

  # Let's ensure -std=c++xx instead of -std=g++xx
  set(CMAKE_CXX_EXTENSIONS OFF)

  # Ensure that we cohere to the C++17 standard
  set(CMAKE_CXX_STANDARD 17)
  set(CMAKE_CXX_STANDARD_REQUIRED ON)

  # Better support of clang based tools
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

  # Enable position independent code
  set(CMAKE_POSITION_INDEPENDENT_CODE ON)

  # Let's nicely support folders in IDEs
  set_property(GLOBAL PROPERTY USE_FOLDERS ON)

  # Include tutorials
  add_subdirectory(tutorial)

endif()

# Include main library
add_subdirectory(source)
