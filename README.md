<div align="center">
  <picture>
    <img width="500" src="./logo.png" alt="DynSOL">
  </picture>
</div>

<p align="center">
  <img alt="C++20" src="https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus&amp;logoColor=white">
  <img alt="Lua 5.1, 5.2, 5.3, 5.4, 5.5, LuaJIT, and Luau" src="https://img.shields.io/badge/Lua-5.1%20%7C%205.2%20%7C%205.3%20%7C%205.4%20%7C%205.5%20%7C%20LuaJIT%20%7C%20Luau-2C2D72?logo=lua&amp;logoColor=white">
  <img alt="License: Apache-2.0" src="https://img.shields.io/badge/license-Apache--2.0-blue">
</p>

---

DynSOL is a dynamic Lua ABI shim for [sol2](https://github.com/ThePhD/sol2) (sol3).\
It resolves the Lua C API from a module handle at load time instead of linking against one Lua version at compile time.\
That lets a module bind to whichever Lua the host process provides, including Garry's Mod's `lua_shared`.

## How it works

`dyn_sol_core.cpp` fills a global `dyn_sol::api` table with function pointers resolved from a loaded Lua module. The headers then redirect the Lua C API names used by sol2 to that table:

- `DYN_SOL_ENABLE` turns the shim on.
- `DYN_SOL_USE_HEADERS` selects the matching vendored Lua headers.
- `DYN_SOL_USE_DEFINES` provides inline wrapper functions that forward to `dyn_sol::api`.
- `DYN_SOL_USE_MACROS` redirects the C API names directly to the table.
- `DYN_SOL_USE_LUA51`, `DYN_SOL_USE_LUA52`, `DYN_SOL_USE_LUA53`, `DYN_SOL_USE_LUA54`, `DYN_SOL_USE_LUA55`, `DYN_SOL_USE_LUAJIT`, or `DYN_SOL_USE_LUAU` select the target ABI.

`dyn_sol.hpp` must be included before `sol.hpp` so the redirection is in place:

```cpp
#include "dyn_sol.hpp"
#include <sol/sol.hpp>
```

If its parent directory is on the include path, the form `#include "dyn_sol/dyn_sol.hpp"` also works.

## Requirements

- A C++20 compiler.
- CMake 3.25 or newer when building through CMake.
- A host process that supplies Lua 5.1, 5.2, 5.3, 5.4, 5.5, LuaJIT 2.1, or Luau 0.750.
- No Lua runtime is bundled. The host provides the library or exports the Lua C API.
- Luau bindings require a Luau-aware sol2 fork that sets `SOL_USE_LUAU`.

## Build

```powershell
cmake -S . -B build -DDYN_SOL_LUA=54
cmake --build build --config Release
```

`DYN_SOL_LUA` accepts `51`, `52`, `53`, `54`, `55`, `jit`, or `luau`, and defaults to `54`.

## Use with CMake

```cmake
add_subdirectory(third_party/dyn_sol)
target_link_libraries(my_module PRIVATE dyn_sol::dyn_sol)
```

Set `DYN_SOL_LUA` before `add_subdirectory` to pick the ABI.
If the target is built for Lua 5.4 or newer, use `DYN_SOL_LUA=54` or `55`, LuaJIT uses `jit`, and Luau uses `luau`.

The target exports the include directories and the `DYN_SOL_ENABLE`, `DYN_SOL_USE_HEADERS`, `DYN_SOL_USE_DEFINES`, and version definitions, so consumers only need to keep the include order right.

## Use without CMake

Compile `dyn_sol_core.cpp` into the module and add the following:

- Include directories: the DynSOL root, and the matching `lua/<version>` directory so sol2 can find `lua.h`.
- Compile definitions: `DYN_SOL_ENABLE`, `DYN_SOL_USE_HEADERS`, `DYN_SOL_USE_DEFINES`, and one `DYN_SOL_USE_LUAxx` definition.

## Loading the Lua library

The module chooses a handle before sol2 touches the API:

| Function | Behavior |
| --- | --- |
| `dyn_sol::handle_from_self` | Finds the Lua module already loaded in the process and binds to it |
| `dyn_sol::handle_from_path` | Uses a library the host already loaded, such as `lua_shared.dll` or `lua_shared.so` |
| `dyn_sol::load_from_path` | Loads a Lua library explicitly, such as `lua54.dll` or `liblua5.4.so` |
| `dyn_sol::bind_to_handle` | Binds to a raw platform handle |

`handle_from_self` scans loaded modules on Windows and probes common library names on both platforms.\
`capability_check`, `is_loaded`, `is_missing`, `unresolved_symbols`, and `unresolved_optional_symbols` report what was found.\
Optional symbols such as `lua_isyieldable` receive a small stub when the host does not export them.

## Direct link mode

Define `DYN_SOL_DIRECT` to link the Lua C API directly instead of resolving it at load time.\
Lunapack defines `LUNAPACK_DIRECT_LUA` for direct-link recipes, and DynSOL treats it as `DYN_SOL_DIRECT`.\
In direct mode `dyn_sol.hpp` includes the selected Lua header set and skips the wrapper and macro redirections, so calls bind to the Lua symbols linked into the artifact.\
For Luau, `dyn_sol_luau_direct.hpp` adds the missing `lua_pushcclosure` and `lua_pushcfunction` overloads, `luaL_ref`, `luaL_unref`, and the loadstring and loadbuffer loaders on top of `luau_compile` and `luau_load`.\
`is_loaded` and `capability_check` return true, and `handle_from_self`, `handle_from_path`, `load_from_path`, and `bind_to_handle` succeed without opening a shared library.\
The consumer links the matching Lua library, which Lunapack bundles for static, shared, and executable artifacts.\
Set `DYN_SOL_DIRECT=ON` when configuring DynSOL with CMake to define `DYN_SOL_DIRECT` for downstream targets.

## Supported Lua versions

| Lua | Header set | ABI differences handled |
| --- | --- | --- |
| 5.1 | `lua/5.1` | `lua_objlen`, void-returning `lua_getglobal`, no `lua_absindex`, no `lua_pcallk`, no `lua_rotate` |
| 5.2 | `lua/5.2` | `lua_tonumberx`, `lua_tointegerx`, `lua_pcallk`, `lua_absindex`, `lua_rawlen` |
| 5.3 | `lua/5.3` | int-returning `lua_getglobal` and `lua_gettable`, `lua_rotate`, integer subtype |
| 5.4 | `lua/5.4` | `lua_newuserdatauv`, `lua_yieldk`, changed `lua_resume` signature |
| 5.5 | `lua/5.5` | seed argument on `lua_newstate`, `luaL_openselectedlibs`, unified GC parameters |
| LuaJIT 2.1 | `lua/jit` | 5.1 ABI plus `jit`, `ffi`, and profile symbols |
| Luau 0.750 | `lua/luau` | `lualib.h` API, 32-bit integers, userdata/vector/buffer helpers, no `__gc` or `lua_dump` |