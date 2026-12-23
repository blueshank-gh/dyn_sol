/*
    DYN-SOL - Dynamic Lua ABI for SOL3
    Provides the indirection of indirect lua implementations to SOL3
*/

#pragma once

#if defined(LUNAPACK_DIRECT_LUA) && !defined(DYN_SOL_DIRECT)
    #define DYN_SOL_DIRECT
#endif

#ifdef SOL_LUA_VERSION_HPP
    #error "dyn_sol.hpp must be included before sol.hpp to correctly redirect Lua API symbols"
#endif

#if defined(DYN_SOL_USE_LUA55) && !defined(DYN_SOL_USE_LUA54)
    #define DYN_SOL_USE_LUA54
#endif

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#if defined(_WIN32) || defined(_WIN64)
    #include <windows.h>
using dyn_handle_t = HMODULE;
#else
    #include <dlfcn.h>
using dyn_handle_t = void*;
#endif

extern "C" {
struct lua_State;
#if defined(DYN_SOL_USE_LUAU)
struct luaL_Strbuf;
struct lua_Callbacks;
struct lua_CompileOptions;
    #if !defined(DYN_SOL_LUAU_HEADERS_INCLUDED)
struct luaL_Reg;
    #endif
#else
struct luaL_Reg;
struct luaL_Buffer;
#endif
struct lua_Debug;
}

namespace dyn_sol
{
    // Type aliases for common lua C API signatures used by SOL
    using lua_CFunction = int (*)(lua_State*);
    using lua_Alloc = void* (*)(void* ud, void* ptr, size_t osize, size_t nsize);
    using lua_Reader = const char* (*)(lua_State * L, void* ud, size_t* sz);
    using lua_Writer = void (*)(lua_State* L, const void* p, size_t sz, void* ud);
    using lua_Continuation = int (*)(lua_State* L, int status);
    using lua_Destructor = void (*)(lua_State* L, void* userdata);
#if defined(LUA_VERSION_NUM)
    using lua_Number = ::lua_Number;
    using lua_Integer = ::lua_Integer;
#elif defined(DYN_SOL_USE_LUAU)
    using lua_Number = double;
    using lua_Integer = int;
#else
    using lua_Number = double;
    #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
    using lua_Integer = long long;
    #else
    using lua_Integer = ptrdiff_t;
    #endif
#endif
#if defined(LUA_VERSION_NUM) && LUA_VERSION_NUM >= 504
    using lua_Unsigned = ::lua_Unsigned;
#elif defined(DYN_SOL_USE_LUAU)
    using lua_Unsigned = unsigned;
#elif defined(DYN_SOL_USE_LUA54)
    using lua_Unsigned = unsigned long long;
#else
    using lua_Unsigned = size_t;
#endif
#if defined(DYN_SOL_USE_LUA52)
    using lua_KContext = int;
    using lua_KFunction = lua_CFunction;
#elif defined(DYN_SOL_USE_LUAU)
    using lua_KContext = ptrdiff_t;
    using lua_KFunction = int (*)(lua_State* L, int status, lua_KContext ctx);
#else
    using lua_KContext = ptrdiff_t;
    using lua_KFunction = int (*)(lua_State* L, int status, lua_KContext ctx);
#endif
#if defined(DYN_SOL_USE_LUAU)
    #if defined(LUA_VECTOR_DOUBLE) && LUA_VECTOR_DOUBLE == 1
    using lua_VectorType = double;
    #else
    using lua_VectorType = float;
    #endif
    using luaL_Buffer = ::luaL_Strbuf;
    using lua_CompileOptions = ::lua_CompileOptions;
    using lua_Callbacks = ::lua_Callbacks;
#endif
    using luaJIT_profile_callback = void (*)(void* data, lua_State* L, int samples, int vmstate);

#if defined(LUA_VERSION_NUM)
    using luaL_Reg = ::luaL_Reg;
#elif defined(DYN_SOL_USE_LUAU) && defined(DYN_SOL_LUAU_HEADERS_INCLUDED)
    using luaL_Reg = ::luaL_Reg;
#else
    struct luaL_Reg
    {
        const char* name;
        lua_CFunction func;
    };
#endif

    // Minimal set - expand this list as SOL3 needs more functions
#if defined(DYN_SOL_USE_LUAU)
    struct lua_api_table
    {
        lua_State* (*lua_newstate)(lua_Alloc f, void* ud);
        void (*lua_close)(lua_State* L);
        lua_State* (*lua_newthread)(lua_State* L);
        lua_State* (*lua_mainthread)(lua_State* L);
        void (*lua_resetthread)(lua_State* L);
        int (*lua_isthreadreset)(lua_State* L);

        int (*lua_absindex)(lua_State* L, int idx);
        int (*lua_gettop)(lua_State* L);
        void (*lua_settop)(lua_State* L, int idx);
        void (*lua_pushvalue)(lua_State* L, int idx);
        void (*lua_remove)(lua_State* L, int idx);
        void (*lua_insert)(lua_State* L, int idx);
        void (*lua_replace)(lua_State* L, int idx);
        int (*lua_checkstack)(lua_State* L, int sz);
        void (*lua_xmove)(lua_State* from, lua_State* to, int n);

        int (*lua_isnumber)(lua_State* L, int idx);
        int (*lua_isstring)(lua_State* L, int idx);
        int (*lua_iscfunction)(lua_State* L, int idx);
        int (*lua_isuserdata)(lua_State* L, int idx);
        int (*lua_type)(lua_State* L, int idx);
        const char* (*lua_typename)(lua_State* L, int tp);
        int (*lua_equal)(lua_State* L, int idx1, int idx2);
        int (*lua_rawequal)(lua_State* L, int idx1, int idx2);
        int (*lua_lessthan)(lua_State* L, int idx1, int idx2);

        lua_Number (*lua_tonumberx)(lua_State* L, int idx, int* isnum);
        lua_Integer (*lua_tointegerx)(lua_State* L, int idx, int* isnum);
        lua_Unsigned (*lua_tounsignedx)(lua_State* L, int idx, int* isnum);
        int (*lua_objlen)(lua_State* L, int idx);
        int (*lua_toboolean)(lua_State* L, int idx);
        const char* (*lua_tolstring)(lua_State* L, int idx, size_t* len);
        lua_CFunction (*lua_tocfunction)(lua_State* L, int idx);
        void* (*lua_touserdata)(lua_State* L, int idx);
        void* (*lua_touserdatatagged)(lua_State* L, int idx, int tag);
        void* (*lua_tolightuserdatatagged)(lua_State* L, int idx, int tag);
        int (*lua_userdatatag)(lua_State* L, int idx);
        lua_State* (*lua_tothread)(lua_State* L, int idx);
        const void* (*lua_topointer)(lua_State* L, int idx);
        const lua_VectorType* (*lua_tovector)(lua_State* L, int idx);
        void* (*lua_tobuffer)(lua_State* L, int idx, size_t* len);

        void (*lua_pushnil)(lua_State* L);
        void (*lua_pushnumber)(lua_State* L, lua_Number n);
        void (*lua_pushinteger)(lua_State* L, lua_Integer n);
        void (*lua_pushunsigned)(lua_State* L, lua_Unsigned n);
        void (*lua_pushlstring)(lua_State* L, const char* s, size_t l);
        void (*lua_pushstring)(lua_State* L, const char* s);
        const char* (*lua_pushvfstring)(lua_State* L, const char* fmt, va_list argp);
        const char* (*lua_pushfstringL)(lua_State* L, const char* fmt, ...);
        void (*lua_pushcclosurek)(lua_State* L, lua_CFunction fn, const char* debugname, int nup, lua_Continuation cont);
        void (*lua_pushboolean)(lua_State* L, int b);
        int (*lua_pushthread)(lua_State* L);
        void (*lua_pushlightuserdatatagged)(lua_State* L, void* p, int tag);
    #if defined(LUA_VECTOR_SIZE) && LUA_VECTOR_SIZE == 4
        void (*lua_pushvector)(lua_State* L, lua_VectorType x, lua_VectorType y, lua_VectorType z, lua_VectorType w);
    #else
        void (*lua_pushvector)(lua_State* L, lua_VectorType x, lua_VectorType y, lua_VectorType z);
    #endif
        void* (*lua_newuserdatatagged)(lua_State* L, size_t sz, int tag);
        void* (*lua_newuserdatadtor)(lua_State* L, size_t sz, lua_Destructor dtor);
        void* (*lua_newbuffer)(lua_State* L, size_t sz);

        int (*lua_gettable)(lua_State* L, int idx);
        int (*lua_getfield)(lua_State* L, int idx, const char* k);
        int (*lua_rawgetfield)(lua_State* L, int idx, const char* k);
        int (*lua_rawget)(lua_State* L, int idx);
        int (*lua_rawgeti)(lua_State* L, int idx, int n);
        int (*lua_rawgetptagged)(lua_State* L, int idx, void* p, int tag);
        void (*lua_createtable)(lua_State* L, int narr, int nrec);
        int (*lua_getmetatable)(lua_State* L, int objindex);
        void (*lua_getfenv)(lua_State* L, int idx);

        void (*lua_settable)(lua_State* L, int idx);
        void (*lua_setfield)(lua_State* L, int idx, const char* k);
        void (*lua_rawsetfield)(lua_State* L, int idx, const char* k);
        void (*lua_rawset)(lua_State* L, int idx);
        void (*lua_rawseti)(lua_State* L, int idx, int n);
        void (*lua_rawsetptagged)(lua_State* L, int idx, void* p, int tag);
        int (*lua_setmetatable)(lua_State* L, int objindex);
        int (*lua_setfenv)(lua_State* L, int idx);

        void (*lua_call)(lua_State* L, int nargs, int nresults);
        int (*lua_pcall)(lua_State* L, int nargs, int nresults, int errfunc);
        int (*lua_cpcall)(lua_State* L, lua_CFunction func, void* ud);
        int (*lua_callyieldable)(lua_State* L, int nargs, int nresults);
        int (*lua_pcallyieldable)(lua_State* L, int nargs, int nresults, int errfunc);
        int (*luau_load)(lua_State* L, const char* chunkname, const char* data, size_t size, int env);
        int (*luau_loadlazy)(lua_State* L, const char* chunkname, const char* data, size_t size, int env, void* owner, void (*release)(void* owner));
        char* (*luau_compile)(const char* source, size_t size, lua_CompileOptions* options, size_t* outsize);

        int (*lua_yield)(lua_State* L, int nresults);
        int (*lua_resume)(lua_State* L, lua_State* from, int narg);
        int (*lua_status)(lua_State* L);
        int (*lua_isyieldable)(lua_State* L);
        int (*lua_costatus)(lua_State* L, lua_State* co);

        int (*lua_gc)(lua_State* L, int what, int data);

        void (*lua_error)(lua_State* L);
        int (*lua_next)(lua_State* L, int idx);
        void (*lua_concat)(lua_State* L, int n);
        lua_Alloc (*lua_getallocf)(lua_State* L, void** ud);
        void (*lua_setuserdatadtor)(lua_State* L, int tag, lua_Destructor dtor);
        lua_Destructor (*lua_getuserdatadtor)(lua_State* L, int tag);
        void (*lua_setuserdatatag)(lua_State* L, int idx, int tag);
        int (*lua_ref)(lua_State* L, int idx);
        int (*lua_unref)(lua_State* L, int ref);
        lua_Callbacks* (*lua_callbacks)(lua_State* L);

        int (*luaopen_base)(lua_State* L);
        int (*luaopen_coroutine)(lua_State* L);
        int (*luaopen_table)(lua_State* L);
        int (*luaopen_os)(lua_State* L);
        int (*luaopen_string)(lua_State* L);
        int (*luaopen_bit32)(lua_State* L);
        int (*luaopen_buffer)(lua_State* L);
        int (*luaopen_utf8)(lua_State* L);
        int (*luaopen_class)(lua_State* L);
        int (*luaopen_math)(lua_State* L);
        int (*luaopen_debug)(lua_State* L);
        int (*luaopen_vector)(lua_State* L);
        int (*luaopen_integer)(lua_State* L);
        void (*luaL_openlibs)(lua_State* L);
        void (*luaL_sandbox)(lua_State* L);
        void (*luaL_sandboxthread)(lua_State* L);

        lua_State* (*luaL_newstate)(void);
        void (*luaL_register)(lua_State* L, const char* libname, const luaL_Reg* l);
        int (*luaL_getmetafield)(lua_State* L, int obj, const char* e);
        int (*luaL_callmeta)(lua_State* L, int obj, const char* e);
        void (*luaL_typeerrorL)(lua_State* L, int narg, const char* tname);
        void (*luaL_argerrorL)(lua_State* L, int numarg, const char* extramsg);
        void (*luaL_errorL)(lua_State* L, const char* fmt, ...);
        const char* (*luaL_checklstring)(lua_State* L, int numArg, size_t* l);
        const char* (*luaL_optlstring)(lua_State* L, int numArg, const char* def, size_t* l);
        lua_Number (*luaL_checknumber)(lua_State* L, int numArg);
        lua_Number (*luaL_optnumber)(lua_State* L, int nArg, lua_Number def);
        lua_Integer (*luaL_checkinteger)(lua_State* L, int numArg);
        lua_Integer (*luaL_optinteger)(lua_State* L, int nArg, lua_Integer def);
        void (*luaL_checkstack)(lua_State* L, int sz, const char* msg);
        void (*luaL_checktype)(lua_State* L, int narg, int t);
        void (*luaL_checkany)(lua_State* L, int narg);
        int (*luaL_newmetatable)(lua_State* L, const char* tname);
        void* (*luaL_checkudata)(lua_State* L, int ud, const char* tname);
        void (*luaL_where)(lua_State* L, int lvl);
        int (*luaL_checkoption)(lua_State* L, int narg, const char* def, const char* const lst[]);
        const char* (*luaL_tolstring)(lua_State* L, int idx, size_t* len);
        const char* (*luaL_findtable)(lua_State* L, int idx, const char* fname, int szhint);
        void (*luaL_traceback)(lua_State* L, lua_State* L1, const char* msg, int level);
        void (*luaL_buffinit)(lua_State* L, luaL_Buffer* B);
        char* (*luaL_prepbuffsize)(luaL_Buffer* B, size_t sz);
        void (*luaL_addlstring)(luaL_Buffer* B, const char* s, size_t l);
        void (*luaL_addvalue)(luaL_Buffer* B);
        void (*luaL_pushresult)(luaL_Buffer* B);
        void (*luaL_pushresultsize)(luaL_Buffer* B, size_t sz);
        char* (*luaL_buffinitsize)(lua_State* L, luaL_Buffer* B, size_t sz);
        int (*luaL_ref)(lua_State* L, int t);
        void (*luaL_unref)(lua_State* L, int t, int ref);
        int (*luaL_loadstring)(lua_State* L, const char* s);
        int (*luaL_loadbuffer)(lua_State* L, const char* buff, size_t sz, const char* name);
        int (*luaL_loadbufferx)(lua_State* L, const char* buff, size_t sz, const char* name, const char* mode);

        int (*lua_getinfo)(lua_State* L, int level, const char* what, struct lua_Debug* ar);
        const char* (*lua_getupvalue)(lua_State* L, int funcindex, int n);
        const char* (*lua_setupvalue)(lua_State* L, int funcindex, int n);

        dyn_handle_t module_handle;
    };
#else
    struct lua_api_table
    {
    // State-management
    #if defined(DYN_SOL_USE_LUA55)
        lua_State* (*lua_newstate)(lua_Alloc f, void* ud, unsigned seed);
    #else
        lua_State* (*lua_newstate)(lua_Alloc f, void* ud);
    #endif
        void (*lua_close)(lua_State* L);
        lua_State* (*lua_newthread)(lua_State* L);
        lua_CFunction (*lua_atpanic)(lua_State* L, lua_CFunction panicf);

        // Basic stack manipulation
        int (*lua_absindex)(lua_State* L, int idx);
        int (*lua_gettop)(lua_State*);
        void (*lua_settop)(lua_State*, int);
        void (*lua_pushvalue)(lua_State*, int);
        void (*lua_rotate)(lua_State* L, int idx, int n);
    #if !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        void (*lua_remove)(lua_State* L, int idx);
        void (*lua_insert)(lua_State* L, int idx);
        void (*lua_replace)(lua_State* L, int idx);
    #endif
        int (*lua_checkstack)(lua_State* L, int sz);
        void (*lua_xmove)(lua_State* from, lua_State* to, int n);

        // Type / predicate helpers
        int (*lua_isnumber)(lua_State* L, int idx);
        int (*lua_isstring)(lua_State* L, int idx);
        int (*lua_iscfunction)(lua_State* L, int idx);
        int (*lua_isuserdata)(lua_State* L, int idx);
        int (*lua_type)(lua_State* L, int idx);
        const char* (*lua_typename)(lua_State* L, int tp);
        int (*lua_equal)(lua_State* L, int idx1, int idx2);
        int (*lua_rawequal)(lua_State* L, int idx1, int idx2);
        int (*lua_lessthan)(lua_State* L, int idx1, int idx2);

    // Conversions
    #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        lua_Number (*lua_tonumber)(lua_State* L, int idx);
        lua_Integer (*lua_tointeger)(lua_State* L, int idx);
        size_t (*lua_objlen)(lua_State* L, int idx);
    #else
        lua_Number (*lua_tonumberx)(lua_State* L, int idx, int* isnum);
        lua_Integer (*lua_tointegerx)(lua_State* L, int idx, int* isnum);
        #if defined(DYN_SOL_USE_LUA54)
        lua_Unsigned (*lua_rawlen)(lua_State* L, int idx);
        #else
        size_t (*lua_rawlen)(lua_State* L, int idx);
        #endif
    #endif
        int (*lua_toboolean)(lua_State* L, int idx);
        const char* (*lua_tolstring)(lua_State* L, int idx, size_t* len);
        lua_CFunction (*lua_tocfunction)(lua_State* L, int idx);
        void* (*lua_touserdata)(lua_State* L, int idx);
        lua_State* (*lua_tothread)(lua_State* L, int idx);
        const void* (*lua_topointer)(lua_State* L, int idx);

        // Push functions
        void (*lua_pushnil)(lua_State* L);
        void (*lua_pushnumber)(lua_State* L, lua_Number n);
        void (*lua_pushinteger)(lua_State* L, lua_Integer n);
    #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        const char* (*lua_pushlstring)(lua_State* L, const char* s, size_t l);
        const char* (*lua_pushstring)(lua_State* L, const char* s);
    #else
        void (*lua_pushlstring)(lua_State* L, const char* s, size_t l);
        void (*lua_pushstring)(lua_State* L, const char* s);
    #endif
        const char* (*lua_pushvfstring)(lua_State* L, const char* fmt, va_list argp);
        const char* (*lua_pushfstring)(lua_State* L, const char* fmt, ...);
        void (*lua_pushcclosure)(lua_State* L, lua_CFunction fn, int n);
        void (*lua_pushboolean)(lua_State* L, int b);
        void (*lua_pushlightuserdata)(lua_State* L, void* p);
        int (*lua_pushthread)(lua_State* L);

    // Get functions
    #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        int (*lua_getglobal)(lua_State* L, const char* var);
        int (*lua_gettable)(lua_State* L, int idx);
        int (*lua_getfield)(lua_State* L, int idx, const char* k);
        int (*lua_rawget)(lua_State* L, int idx);
    #else
        void (*lua_getglobal)(lua_State* L, const char* var);
        void (*lua_gettable)(lua_State* L, int idx);
        void (*lua_getfield)(lua_State* L, int idx, const char* k);
        void (*lua_rawget)(lua_State* L, int idx);
    #endif
    #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        int (*lua_rawgeti)(lua_State* L, int idx, lua_Integer n);
    #else
        void (*lua_rawgeti)(lua_State* L, int idx, int n);
    #endif
        void (*lua_createtable)(lua_State* L, int narr, int nrec);
        void* (*lua_newuserdatauv)(lua_State* L, size_t sz, int nuvalue);
        void* (*lua_newuserdata)(lua_State* L, size_t sz);
        int (*lua_getmetatable)(lua_State* L, int objindex);
        void (*lua_getfenv)(lua_State* L, int idx);

        // Set functions
        void (*lua_settable)(lua_State* L, int idx);
        void (*lua_setfield)(lua_State* L, int idx, const char* k);
        void (*lua_rawset)(lua_State* L, int idx);
    #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        void (*lua_rawseti)(lua_State* L, int idx, lua_Integer n);
    #else
        void (*lua_rawseti)(lua_State* L, int idx, int n);
    #endif
        int (*lua_setmetatable)(lua_State* L, int objindex);
        int (*lua_setfenv)(lua_State* L, int idx);
        void (*lua_setglobal)(lua_State* L, const char* name);

        // Call / protected call
        void (*lua_call)(lua_State* L, int nargs, int nresults);
        int (*lua_pcall)(lua_State* L, int nargs, int nresults, int errfunc);
        void (*lua_callk)(lua_State* L, int nargs, int nresults, lua_KContext ctx, lua_KFunction k);
        int (*lua_pcallk)(lua_State* L, int nargs, int nresults, int errfunc, lua_KContext ctx, lua_KFunction k);
        int (*lua_cpcall)(lua_State* L, lua_CFunction func, void* ud);
    #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        int (*lua_load)(lua_State* L, lua_Reader reader, void* dt, const char* chunkname, const char* mode);
    #else
        int (*lua_load)(lua_State* L, lua_Reader reader, void* dt, const char* chunkname);
    #endif
    #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        int (*lua_dump)(lua_State* L, lua_Writer writer, void* data, int strip);
    #else
        int (*lua_dump)(lua_State* L, lua_Writer writer, void* data);
    #endif

        // Coroutine helpers
        int (*lua_isyieldable)(lua_State*);
    #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        int (*lua_yield)(lua_State* L, int nresults);
    #else
        int (*lua_yieldk)(lua_State* L, int nresults, lua_KContext ctx, lua_KFunction k);
    #endif
    #if defined(DYN_SOL_USE_LUA54)
        int (*lua_resume)(lua_State* L, lua_State* from, int narg, int* nresults);
    #elif defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53)
        int (*lua_resume)(lua_State* L, lua_State* from, int narg);
    #else
        int (*lua_resume)(lua_State* L, int narg);
    #endif
        int (*lua_status)(lua_State* L);

        // Garbage collector
        int (*lua_gc)(lua_State* L, int what, int data);

        // Miscellaneous
        int (*lua_error)(lua_State* L);
        int (*lua_next)(lua_State* L, int idx);
        void (*lua_concat)(lua_State* L, int n);
        lua_Alloc (*lua_getallocf)(lua_State* L, void** ud);
        void (*lua_setallocf)(lua_State* L, lua_Alloc f, void* ud);

        // Libraries
        int (*luaopen_base)(lua_State* L);
        int (*luaopen_table)(lua_State* L);
        int (*luaopen_io)(lua_State* L);
        int (*luaopen_os)(lua_State* L);
        int (*luaopen_string)(lua_State* L);
        int (*luaopen_math)(lua_State* L);
        int (*luaopen_bit)(lua_State* L);
        int (*luaopen_debug)(lua_State* L);
        int (*luaopen_package)(lua_State* L);
        void (*luaL_openlibs)(lua_State* L);
    #if defined(DYN_SOL_USE_LUA55)
        void (*luaL_openselectedlibs)(lua_State* L, int load, int preload);
        unsigned (*luaL_makeseed)(lua_State* L);
    #endif

        // Auxillary
        void (*luaL_openlib)(lua_State* L, const char* libname, const luaL_Reg* l, int nup);
        void (*luaL_register)(lua_State* L, const char* libname, const luaL_Reg* l);
        int (*luaL_getmetafield)(lua_State* L, int obj, const char* e);
        int (*luaL_callmeta)(lua_State* L, int obj, const char* e);
        int (*luaL_typerror)(lua_State* L, int narg, const char* tname);
        int (*luaL_argerror)(lua_State* L, int numarg, const char* extramsg);
        const char* (*luaL_checklstring)(lua_State* L, int numArg, size_t* l);
        const char* (*luaL_optlstring)(lua_State* L, int numArg, const char* def, size_t* l);
        lua_Number (*luaL_checknumber)(lua_State* L, int numArg);
        lua_Number (*luaL_optnumber)(lua_State* L, int nArg, lua_Number def);
        lua_Integer (*luaL_checkinteger)(lua_State* L, int numArg);
        lua_Integer (*luaL_optinteger)(lua_State* L, int nArg, lua_Integer def);
        void (*luaL_checkstack)(lua_State* L, int sz, const char* msg);
        void (*luaL_checktype)(lua_State* L, int narg, int t);
        void (*luaL_checkany)(lua_State* L, int narg);
        int (*luaL_newmetatable)(lua_State* L, const char* tname);
        void* (*luaL_checkudata)(lua_State* L, int ud, const char* tname);
        void (*luaL_where)(lua_State* L, int lvl);
        int (*luaL_error)(lua_State* L, const char* fmt, ...);
        int (*luaL_checkoption)(lua_State* L, int narg, const char* def, const char* const lst[]);
        int (*luaL_ref)(lua_State* L, int t);
        void (*luaL_unref)(lua_State* L, int t, int ref);
    #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        int (*luaL_loadfile)(lua_State* L, const char* filename);
        int (*luaL_loadbuffer)(lua_State* L, const char* buff, size_t sz, const char* name);
    #endif
        int (*luaL_loadstring)(lua_State* L, const char* s);
        int (*luaL_loadbufferx)(lua_State* L, const char* buff, size_t sz, const char* name, const char* mode);
        lua_State* (*luaL_newstate)(void);
        const char* (*luaL_gsub)(lua_State* L, const char* s, const char* p, const char* r);
        const char* (*luaL_findtable)(lua_State* L, int idx, const char* fname, int szhint);
        void (*luaL_buffinit)(lua_State* L, luaL_Buffer* B);
    #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        char* (*luaL_prepbuffer)(luaL_Buffer* B);
    #endif
        void (*luaL_addlstring)(luaL_Buffer* B, const char* s, size_t l);
        void (*luaL_addstring)(luaL_Buffer* B, const char* s);
        void (*luaL_addvalue)(luaL_Buffer* B);
        void (*luaL_pushresult)(luaL_Buffer* B);

        // LuaJIT (2.1.0-beta3)
        int (*luaopen_jit)(lua_State* L);
        int (*luaopen_ffi)(lua_State* L);
        int (*luaJIT_setmode)(lua_State* L, int idx, int mode);
        void (*luaJIT_profile_start)(lua_State* L, const char* mode, luaJIT_profile_callback cb, void* data);
        void (*luaJIT_profile_stop)(lua_State* L);
        const char* (*luaJIT_profile_dumpstack)(lua_State* L, const char* fmt, int depth, size_t* len);
        void (*LUAJIT_VERSION_SYM)(void);

    // 5.2+ stack helpers
    #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        int (*lua_compare)(lua_State* L, int idx1, int idx2, int op);
        void (*lua_len)(lua_State* L, int idx);
        #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        int (*lua_rawgetp)(lua_State* L, int idx, const void* p);
        #else
        void (*lua_rawgetp)(lua_State* L, int idx, const void* p);
        #endif
        void (*lua_rawsetp)(lua_State* L, int idx, const void* p);
        void (*lua_arith)(lua_State* L, int op);
        #if defined(DYN_SOL_USE_LUA54)
        lua_Number (*lua_version)(lua_State* L);
        #else
        const lua_Number* (*lua_version)(lua_State* L);
        #endif
    #endif

    // 5.3+ integer and numeric-index helpers
    #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        void (*lua_copy)(lua_State* L, int fromidx, int toidx);
        int (*lua_geti)(lua_State* L, int idx, lua_Integer n);
        void (*lua_seti)(lua_State* L, int idx, lua_Integer n);
        int (*lua_isinteger)(lua_State* L, int idx);
    #endif

    // User values
    #if defined(DYN_SOL_USE_LUA52)
        void (*lua_getuservalue)(lua_State* L, int idx);
        void (*lua_setuservalue)(lua_State* L, int idx);
    #elif defined(DYN_SOL_USE_LUA53)
        int (*lua_getuservalue)(lua_State* L, int idx);
        void (*lua_setuservalue)(lua_State* L, int idx);
    #elif defined(DYN_SOL_USE_LUA54)
        int (*lua_getiuservalue)(lua_State* L, int idx, int n);
        int (*lua_setiuservalue)(lua_State* L, int idx, int n);
    #endif

        // Debug / introspection
        int (*lua_getstack)(lua_State* L, int level, struct lua_Debug* ar);
        int (*lua_getinfo)(lua_State* L, const char* what, struct lua_Debug* ar);
        const char* (*lua_getupvalue)(lua_State* L, int funcindex, int n);
        const char* (*lua_setupvalue)(lua_State* L, int funcindex, int n);

    // 5.2+ auxiliary-library helpers used by sol2
    #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        void (*luaL_setfuncs)(lua_State* L, const luaL_Reg* l, int nup);
        void (*luaL_requiref)(lua_State* L, const char* modname, lua_CFunction openf, int glb);
        #if defined(DYN_SOL_USE_LUA52)
        int (*luaL_len)(lua_State* L, int idx);
        #else
        lua_Integer (*luaL_len)(lua_State* L, int idx);
        #endif
        const char* (*luaL_tolstring)(lua_State* L, int idx, size_t* len);
        void (*luaL_setmetatable)(lua_State* L, const char* tname);
        void* (*luaL_testudata)(lua_State* L, int ud, const char* tname);
        int (*luaL_loadfilex)(lua_State* L, const char* filename, const char* mode);
        int (*luaL_getsubtable)(lua_State* L, int idx, const char* fname);
        void (*luaL_traceback)(lua_State* L, lua_State* L1, const char* msg, int level);
        char* (*luaL_prepbuffsize)(luaL_Buffer* B, size_t sz);
        void (*luaL_pushresultsize)(luaL_Buffer* B, size_t sz);
        char* (*luaL_buffinitsize)(lua_State* L, luaL_Buffer* B, size_t sz);
        size_t (*lua_stringtonumber)(lua_State* L, const char* s);
        #if defined(DYN_SOL_USE_LUA52)
        void (*luaL_checkversion_)(lua_State* L, lua_Number ver);
        #else
        void (*luaL_checkversion_)(lua_State* L, lua_Number ver, size_t sz);
        #endif
    #endif

        // stored handle - not part of C API but useful
        dyn_handle_t module_handle;
    };
#endif

    // The single global API table used by macros
    extern lua_api_table api;

    bool handle_from_path(const char* path, std::string* out_error = nullptr);
    bool handle_from_self(std::string* out_error = nullptr);
    bool load_from_path(const char* path, std::string* out_error = nullptr);
    bool bind_to_handle(dyn_handle_t handle, std::string* out_error = nullptr);
    void unload();
    bool is_loaded();
    bool is_missing(std::string name);
    bool capability_check(std::string* out_error = nullptr);
    std::vector<std::string> unresolved_symbols();
    std::vector<std::string> unresolved_optional_symbols();
} // namespace dyn_sol
