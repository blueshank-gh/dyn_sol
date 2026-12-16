/*
    DYN-SOL - Dynamic Lua ABI for SOL3
    Provides the indirection of indirect lua implementations to SOL3
    !!! Please include this header BEFORE SOL3 is included into your projects !!!
    !!! Make sure you have the correct lua headers (not actual source code) !!!
    !!! Make sure to create "fake" headers of lua.h, luaconf.h, lauxlib.h, lualib.h, luajit.h !!!
    LuaU support requires a Luau-aware SOL fork.
*/

#ifdef DYN_SOL_ENABLE
    #ifdef DYN_SOL_USE_HEADERS
        // TODO: also have a mode for "redirected headers" in-case you don't want to use the base ones.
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

        #if defined(DYN_SOL_USE_LUAU)
            #define DYN_SOL_LUAU_HEADERS_INCLUDED
        #endif
    #endif

    #ifdef DYN_SOL_USE_DEFINES
        #include "dyn_sol_define.hpp"
    #endif

    #ifdef DYN_SOL_USE_MACROS
        #include "dyn_sol_macro.hpp"
    #endif
#endif