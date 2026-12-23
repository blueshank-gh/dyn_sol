/*
    DYN-SOL - Dynamic Lua ABI for SOL3
    Provides the indirection of indirect lua implementations to SOL3
*/

#pragma once

#if defined(DYN_SOL_DIRECT) && defined(__cplusplus)
extern "C" {
#endif

#if defined(DYN_SOL_USE_LUA51)
    #include "lua/5.1/lua.h"
    #include "lua/5.1/lauxlib.h"
    #include "lua/5.1/lualib.h"
#elif defined(DYN_SOL_USE_LUA52)
    #include "lua/5.2/lua.h"
    #include "lua/5.2/lauxlib.h"
    #include "lua/5.2/lualib.h"
#elif defined(DYN_SOL_USE_LUA53)
    #include "lua/5.3/lua.h"
    #include "lua/5.3/lauxlib.h"
    #include "lua/5.3/lualib.h"
#elif defined(DYN_SOL_USE_LUA55)
    #include "lua/5.5/lua.h"
    #include "lua/5.5/lauxlib.h"
    #include "lua/5.5/lualib.h"
#elif defined(DYN_SOL_USE_LUA54)
    #include "lua/5.4/lua.h"
    #include "lua/5.4/lauxlib.h"
    #include "lua/5.4/lualib.h"
#elif defined(DYN_SOL_USE_LUAJIT)
    #include "lua/jit/lua.h"
    #include "lua/jit/lauxlib.h"
    #include "lua/jit/lualib.h"
    #include "lua/jit/luajit.h"
#elif defined(DYN_SOL_USE_LUAU)
    #include "lua/luau/lua.h"
    #include "lua/luau/lualib.h"
    #include "lua/luau/luacode.h"
#else
    #include "lua/5.1/lua.h"
    #include "lua/5.1/lauxlib.h"
    #include "lua/5.1/lualib.h"
#endif

#if defined(DYN_SOL_DIRECT) && defined(__cplusplus)
}
#endif
