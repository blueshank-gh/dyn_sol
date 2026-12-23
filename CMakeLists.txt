cmake_minimum_required(VERSION 3.25)

project(dyn_sol VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(DYN_SOL_LUA "54" CACHE STRING "Lua target family: 51, 52, 53, 54, 55, jit, or luau")
set_property(CACHE DYN_SOL_LUA PROPERTY STRINGS 51 52 53 54 55 jit luau)
option(DYN_SOL_DIRECT "Link the Lua C API directly instead of resolving it at load time" OFF)

if(DYN_SOL_LUA STREQUAL "51")
    set(DYN_SOL_LUA_DEFINE DYN_SOL_USE_LUA51)
    set(DYN_SOL_LUA_INCDIR "${CMAKE_CURRENT_SOURCE_DIR}/lua/5.1")
elseif(DYN_SOL_LUA STREQUAL "52")
    set(DYN_SOL_LUA_DEFINE DYN_SOL_USE_LUA52)
    set(DYN_SOL_LUA_INCDIR "${CMAKE_CURRENT_SOURCE_DIR}/lua/5.2")
elseif(DYN_SOL_LUA STREQUAL "53")
    set(DYN_SOL_LUA_DEFINE DYN_SOL_USE_LUA53)
    set(DYN_SOL_LUA_INCDIR "${CMAKE_CURRENT_SOURCE_DIR}/lua/5.3")
elseif(DYN_SOL_LUA STREQUAL "54")
    set(DYN_SOL_LUA_DEFINE DYN_SOL_USE_LUA54)
    set(DYN_SOL_LUA_INCDIR "${CMAKE_CURRENT_SOURCE_DIR}/lua/5.4")
elseif(DYN_SOL_LUA STREQUAL "55")
    set(DYN_SOL_LUA_DEFINE DYN_SOL_USE_LUA55)
    set(DYN_SOL_LUA_INCDIR "${CMAKE_CURRENT_SOURCE_DIR}/lua/5.5")
elseif(DYN_SOL_LUA STREQUAL "jit")
    set(DYN_SOL_LUA_DEFINE DYN_SOL_USE_LUAJIT)
    set(DYN_SOL_LUA_INCDIR "${CMAKE_CURRENT_SOURCE_DIR}/lua/jit")
elseif(DYN_SOL_LUA STREQUAL "luau")
    set(DYN_SOL_LUA_DEFINE DYN_SOL_USE_LUAU)
    set(DYN_SOL_LUA_INCDIR "${CMAKE_CURRENT_SOURCE_DIR}/lua/luau")
else()
    message(FATAL_ERROR "Unknown DYN_SOL_LUA='${DYN_SOL_LUA}'. Use 51, 52, 53, 54, 55, jit, or luau.")
endif()

add_library(dyn_sol STATIC dyn_sol_core.cpp)
add_library(dyn_sol::dyn_sol ALIAS dyn_sol)

target_compile_definitions(dyn_sol
    PUBLIC
        DYN_SOL_ENABLE
        DYN_SOL_USE_HEADERS
        DYN_SOL_USE_DEFINES
        ${DYN_SOL_LUA_DEFINE}
)

if(DYN_SOL_DIRECT)
    target_compile_definitions(dyn_sol PUBLIC DYN_SOL_DIRECT)
endif()

target_include_directories(dyn_sol
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${DYN_SOL_LUA_INCDIR}
)

target_compile_features(dyn_sol PUBLIC cxx_std_20)

if(UNIX AND NOT APPLE AND NOT DYN_SOL_DIRECT)
    target_link_libraries(dyn_sol PUBLIC ${CMAKE_DL_LIBS})
endif()

option(DYN_SOL_BUILD_TESTS "Build the dyn_sol smoke test" OFF)
if(DYN_SOL_BUILD_TESTS)
    enable_testing()
    set(DYN_SOL_TEST_LUA_LIBRARY "" CACHE FILEPATH "Path to the Lua shared library used by the smoke test")
    add_executable(dyn_sol_smoke tests/smoke.cpp)
    target_link_libraries(dyn_sol_smoke PRIVATE dyn_sol::dyn_sol)
    if(DYN_SOL_DIRECT)
        if(DYN_SOL_TEST_LUA_LIBRARY)
            target_link_libraries(dyn_sol_smoke PRIVATE "${DYN_SOL_TEST_LUA_LIBRARY}")
        else()
            message(WARNING "DYN_SOL_DIRECT tests need DYN_SOL_TEST_LUA_LIBRARY to link against Lua.")
        endif()
    endif()
    add_test(NAME dyn_sol_smoke COMMAND dyn_sol_smoke "${DYN_SOL_TEST_LUA_LIBRARY}")
    set_tests_properties(dyn_sol_smoke PROPERTIES SKIP_RETURN_CODE 77)
endif()

option(DYN_SOL_BUILD_EXAMPLE "Build the sol2 example when sol2 is available" OFF)
if(DYN_SOL_BUILD_EXAMPLE)
    find_package(sol2 CONFIG QUIET)
    if(sol2_FOUND)
        add_executable(dyn_sol_basic examples/basic.cpp)
        target_link_libraries(dyn_sol_basic PRIVATE dyn_sol::dyn_sol sol2::sol2)
    else()
        message(WARNING "DYN_SOL_BUILD_EXAMPLE is ON but sol2 was not found, the example is skipped.")
    endif()
endif()
