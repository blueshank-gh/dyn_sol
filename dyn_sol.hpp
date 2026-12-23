/*
    DYN-SOL - Dynamic Lua ABI for SOL3
    Provides the indirection of indirect lua implementations to SOL3
    !!! Please include this header BEFORE SOL3 is included into your projects !!!
    !!! Make sure you have the correct lua headers (not actual source code) !!!
    !!! Make sure to create "fake" headers of lua.h, luaconf.h, lauxlib.h, lualib.h, luajit.h !!!
    LuaU support requires a Luau-aware SOL fork.
*/

#if defined(LUNAPACK_DIRECT_LUA) && !defined(DYN_SOL_DIRECT)
    #define DYN_SOL_DIRECT
#endif

#ifdef DYN_SOL_DIRECT
    #ifndef DYN_SOL_ENABLE
        #define DYN_SOL_ENABLE
    #endif

    #include "dyn_sol_headers.hpp"

    #if defined(DYN_SOL_USE_LUAU)
        #define DYN_SOL_LUAU_HEADERS_INCLUDED
        #include "dyn_sol_luau_direct.hpp"
    #endif

    #include "dyn_sol_core.hpp"
#elif defined(DYN_SOL_ENABLE)
    #ifdef DYN_SOL_USE_HEADERS
        #include "dyn_sol_headers.hpp"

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