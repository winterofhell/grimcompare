cmake_minimum_required(VERSION 3.25)
project(GDCompare VERSION 1.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

function(gdc_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
  endif()
endfunction()

enable_testing()
add_subdirectory(core)
add_subdirectory(installer)
add_subdirectory(tools)
add_subdirectory(tests)

# The adapter shares the game's dynamic CRT (/MD), so a static-CRT tree (presets win, setup-win) leaves it out.
if(WIN32 AND NOT CMAKE_MSVC_RUNTIME_LIBRARY STREQUAL "MultiThreaded")
  add_subdirectory(adapter)
endif()
