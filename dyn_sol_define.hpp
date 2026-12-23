/*
    DYN-SOL - Dynamic Lua ABI for SOL3
    Provides the indirection of indirect lua implementations to SOL3
*/

#pragma once

#include "dyn_sol_core.hpp"

#if !defined(DYN_SOL_DIRECT)

    #if defined(DYN_SOL_ENABLE) && defined(DYN_SOL_USE_LUAU)

        #include <cstdlib>

using _lua_Number = dyn_sol::lua_Number;
using _lua_Integer = dyn_sol::lua_Integer;
using _lua_Unsigned = dyn_sol::lua_Unsigned;
using _lua_Alloc = dyn_sol::lua_Alloc;
using _lua_CFunction = dyn_sol::lua_CFunction;
using _lua_Continuation = dyn_sol::lua_Continuation;
using _lua_Destructor = dyn_sol::lua_Destructor;
using _lua_VectorType = dyn_sol::lua_VectorType;
using _lua_Reader = dyn_sol::lua_Reader;

        #undef lua_pushcclosure
        #undef lua_pushcfunction

inline void(lua_pushcclosure)(lua_State* L, _lua_CFunction fn, int n)
{
    dyn_sol::api.lua_pushcclosurek(L, fn, nullptr, n, nullptr);
}

inline void(lua_pushcclosure)(lua_State* L, _lua_CFunction fn, const char* debugname, int n)
{
    dyn_sol::api.lua_pushcclosurek(L, fn, debugname, n, nullptr);
}

inline void(lua_pushcfunction)(lua_State* L, _lua_CFunction fn)
{
    dyn_sol::api.lua_pushcclosurek(L, fn, nullptr, 0, nullptr);
}

inline lua_State*(lua_newstate)(_lua_Alloc f, void* ud)
{
    return dyn_sol::api.lua_newstate(f, ud);
}

inline void(lua_close)(lua_State* L)
{
    return dyn_sol::api.lua_close(L);
}

inline lua_State*(lua_newthread)(lua_State * L)
{
    return dyn_sol::api.lua_newthread(L);
}

inline lua_State*(lua_mainthread)(lua_State * L)
{
    return dyn_sol::api.lua_mainthread(L);
}

inline void(lua_resetthread)(lua_State* L)
{
    return dyn_sol::api.lua_resetthread(L);
}

inline int(lua_isthreadreset)(lua_State* L)
{
    return dyn_sol::api.lua_isthreadreset(L);
}

inline int(lua_absindex)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_absindex(L, idx);
}

inline int(lua_gettop)(lua_State* L)
{
    return dyn_sol::api.lua_gettop(L);
}

inline void(lua_settop)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_settop(L, idx);
}

inline void(lua_pushvalue)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_pushvalue(L, idx);
}

inline void(lua_remove)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_remove(L, idx);
}

inline void(lua_insert)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_insert(L, idx);
}

inline void(lua_replace)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_replace(L, idx);
}

inline int(lua_checkstack)(lua_State* L, int sz)
{
    return dyn_sol::api.lua_checkstack(L, sz);
}

inline void(lua_xmove)(lua_State* from, lua_State* to, int n)
{
    return dyn_sol::api.lua_xmove(from, to, n);
}

inline int(lua_isnumber)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_isnumber(L, idx);
}

inline int(lua_isstring)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_isstring(L, idx);
}

inline int(lua_iscfunction)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_iscfunction(L, idx);
}

inline int(lua_isuserdata)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_isuserdata(L, idx);
}

inline int(lua_type)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_type(L, idx);
}

inline const char*(lua_typename)(lua_State * L, int tp)
{
    return dyn_sol::api.lua_typename(L, tp);
}

inline int(lua_equal)(lua_State* L, int idx1, int idx2)
{
    return dyn_sol::api.lua_equal(L, idx1, idx2);
}

inline int(lua_rawequal)(lua_State* L, int idx1, int idx2)
{
    return dyn_sol::api.lua_rawequal(L, idx1, idx2);
}

inline int(lua_lessthan)(lua_State* L, int idx1, int idx2)
{
    return dyn_sol::api.lua_lessthan(L, idx1, idx2);
}

inline _lua_Number(lua_tonumberx)(lua_State* L, int idx, int* isnum)
{
    return dyn_sol::api.lua_tonumberx(L, idx, isnum);
}

inline _lua_Integer(lua_tointegerx)(lua_State* L, int idx, int* isnum)
{
    return dyn_sol::api.lua_tointegerx(L, idx, isnum);
}

inline _lua_Unsigned(lua_tounsignedx)(lua_State* L, int idx, int* isnum)
{
    return dyn_sol::api.lua_tounsignedx(L, idx, isnum);
}

inline int(lua_objlen)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_objlen(L, idx);
}

inline int(lua_toboolean)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_toboolean(L, idx);
}

inline const char*(lua_tolstring)(lua_State * L, int idx, size_t* len)
{
    return dyn_sol::api.lua_tolstring(L, idx, len);
}

inline _lua_CFunction(lua_tocfunction)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_tocfunction(L, idx);
}

inline void*(lua_touserdata)(lua_State * L, int idx)
{
    return dyn_sol::api.lua_touserdata(L, idx);
}

inline void*(lua_touserdatatagged)(lua_State * L, int idx, int tag)
{
    return dyn_sol::api.lua_touserdatatagged(L, idx, tag);
}

inline void*(lua_tolightuserdatatagged)(lua_State * L, int idx, int tag)
{
    return dyn_sol::api.lua_tolightuserdatatagged(L, idx, tag);
}

inline int(lua_userdatatag)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_userdatatag(L, idx);
}

inline lua_State*(lua_tothread)(lua_State * L, int idx)
{
    return dyn_sol::api.lua_tothread(L, idx);
}

inline const void*(lua_topointer)(lua_State * L, int idx)
{
    return dyn_sol::api.lua_topointer(L, idx);
}

inline const _lua_VectorType*(lua_tovector)(lua_State * L, int idx)
{
    return dyn_sol::api.lua_tovector(L, idx);
}

inline void*(lua_tobuffer)(lua_State * L, int idx, size_t* len)
{
    return dyn_sol::api.lua_tobuffer(L, idx, len);
}

inline void(lua_pushnil)(lua_State* L)
{
    return dyn_sol::api.lua_pushnil(L);
}

inline void(lua_pushnumber)(lua_State* L, _lua_Number n)
{
    return dyn_sol::api.lua_pushnumber(L, n);
}

inline void(lua_pushinteger)(lua_State* L, _lua_Integer n)
{
    return dyn_sol::api.lua_pushinteger(L, n);
}

inline void(lua_pushunsigned)(lua_State* L, _lua_Unsigned n)
{
    return dyn_sol::api.lua_pushunsigned(L, n);
}

inline void(lua_pushlstring)(lua_State* L, const char* s, size_t l)
{
    return dyn_sol::api.lua_pushlstring(L, s, l);
}

inline void(lua_pushstring)(lua_State* L, const char* s)
{
    return dyn_sol::api.lua_pushstring(L, s);
}

inline const char*(lua_pushvfstring)(lua_State * L, const char* fmt, va_list argp)
{
    return dyn_sol::api.lua_pushvfstring(L, fmt, argp);
}

inline const char*(lua_pushfstringL)(lua_State * L, const char* fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    const char* r = dyn_sol::api.lua_pushvfstring(L, fmt, a);
    va_end(a);
    return r;
}

inline void(lua_pushcclosurek)(lua_State* L, _lua_CFunction fn, const char* debugname, int nup, _lua_Continuation cont)
{
    return dyn_sol::api.lua_pushcclosurek(L, fn, debugname, nup, cont);
}

inline void(lua_pushboolean)(lua_State* L, int b)
{
    return dyn_sol::api.lua_pushboolean(L, b);
}

inline int(lua_pushthread)(lua_State* L)
{
    return dyn_sol::api.lua_pushthread(L);
}

inline void(lua_pushlightuserdatatagged)(lua_State* L, void* p, int tag)
{
    return dyn_sol::api.lua_pushlightuserdatatagged(L, p, tag);
}

        #if defined(LUA_VECTOR_SIZE) && LUA_VECTOR_SIZE == 4
inline void(lua_pushvector)(lua_State* L, _lua_VectorType x, _lua_VectorType y, _lua_VectorType z, _lua_VectorType w)
{
    return dyn_sol::api.lua_pushvector(L, x, y, z, w);
}
        #else
inline void(lua_pushvector)(lua_State* L, _lua_VectorType x, _lua_VectorType y, _lua_VectorType z)
{
    return dyn_sol::api.lua_pushvector(L, x, y, z);
}
        #endif

inline void*(lua_newuserdatatagged)(lua_State * L, size_t sz, int tag)
{
    return dyn_sol::api.lua_newuserdatatagged(L, sz, tag);
}

inline void*(lua_newuserdatadtor)(lua_State * L, size_t sz, _lua_Destructor dtor)
{
    return dyn_sol::api.lua_newuserdatadtor(L, sz, dtor);
}

inline void*(lua_newbuffer)(lua_State * L, size_t sz)
{
    return dyn_sol::api.lua_newbuffer(L, sz);
}

inline int(lua_gettable)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_gettable(L, idx);
}

inline int(lua_getfield)(lua_State* L, int idx, const char* k)
{
    return dyn_sol::api.lua_getfield(L, idx, k);
}

inline int(lua_rawgetfield)(lua_State* L, int idx, const char* k)
{
    return dyn_sol::api.lua_rawgetfield(L, idx, k);
}

inline int(lua_rawget)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_rawget(L, idx);
}

inline int(lua_rawgeti)(lua_State* L, int idx, int n)
{
    return dyn_sol::api.lua_rawgeti(L, idx, n);
}

inline int(lua_rawgetptagged)(lua_State* L, int idx, void* p, int tag)
{
    return dyn_sol::api.lua_rawgetptagged(L, idx, p, tag);
}

inline void(lua_createtable)(lua_State* L, int narr, int nrec)
{
    return dyn_sol::api.lua_createtable(L, narr, nrec);
}

inline int(lua_getmetatable)(lua_State* L, int objindex)
{
    return dyn_sol::api.lua_getmetatable(L, objindex);
}

inline void(lua_getfenv)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_getfenv(L, idx);
}

inline void(lua_settable)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_settable(L, idx);
}

inline void(lua_setfield)(lua_State* L, int idx, const char* k)
{
    return dyn_sol::api.lua_setfield(L, idx, k);
}

inline void(lua_rawsetfield)(lua_State* L, int idx, const char* k)
{
    return dyn_sol::api.lua_rawsetfield(L, idx, k);
}

inline void(lua_rawset)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_rawset(L, idx);
}

inline void(lua_rawseti)(lua_State* L, int idx, int n)
{
    return dyn_sol::api.lua_rawseti(L, idx, n);
}

inline void(lua_rawsetptagged)(lua_State* L, int idx, void* p, int tag)
{
    return dyn_sol::api.lua_rawsetptagged(L, idx, p, tag);
}

inline int(lua_setmetatable)(lua_State* L, int objindex)
{
    return dyn_sol::api.lua_setmetatable(L, objindex);
}

inline int(lua_setfenv)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_setfenv(L, idx);
}

inline void(lua_call)(lua_State* L, int nargs, int nresults)
{
    return dyn_sol::api.lua_call(L, nargs, nresults);
}

inline int(lua_pcall)(lua_State* L, int nargs, int nresults, int errfunc)
{
    return dyn_sol::api.lua_pcall(L, nargs, nresults, errfunc);
}

inline int(lua_cpcall)(lua_State* L, _lua_CFunction func, void* ud)
{
    return dyn_sol::api.lua_cpcall(L, func, ud);
}

inline int(lua_callyieldable)(lua_State* L, int nargs, int nresults)
{
    return dyn_sol::api.lua_callyieldable(L, nargs, nresults);
}

inline int(lua_pcallyieldable)(lua_State* L, int nargs, int nresults, int errfunc)
{
    return dyn_sol::api.lua_pcallyieldable(L, nargs, nresults, errfunc);
}

inline int(luau_load)(lua_State* L, const char* chunkname, const char* data, size_t size, int env)
{
    return dyn_sol::api.luau_load(L, chunkname, data, size, env);
}

inline int(luau_loadlazy)(lua_State* L, const char* chunkname, const char* data, size_t size, int env, void* owner, void (*release)(void* owner))
{
    return dyn_sol::api.luau_loadlazy(L, chunkname, data, size, env, owner, release);
}

inline char*(luau_compile)(const char* source, size_t size, lua_CompileOptions* options, size_t* outsize)
{
    return dyn_sol::api.luau_compile(source, size, options, outsize);
}

inline int(lua_yield)(lua_State* L, int nresults)
{
    return dyn_sol::api.lua_yield(L, nresults);
}

inline int(lua_resume)(lua_State* L, lua_State* from, int narg)
{
    return dyn_sol::api.lua_resume(L, from, narg);
}

inline int(lua_status)(lua_State* L)
{
    return dyn_sol::api.lua_status(L);
}

inline int(lua_isyieldable)(lua_State* L)
{
    return dyn_sol::api.lua_isyieldable(L);
}

inline int(lua_costatus)(lua_State* L, lua_State* co)
{
    return dyn_sol::api.lua_costatus(L, co);
}

inline int(lua_gc)(lua_State* L, int what, int data)
{
    return dyn_sol::api.lua_gc(L, what, data);
}

inline void(lua_error)(lua_State* L)
{
    dyn_sol::api.lua_error(L);
    std::abort();
}

inline int(lua_next)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_next(L, idx);
}

inline void(lua_concat)(lua_State* L, int n)
{
    return dyn_sol::api.lua_concat(L, n);
}

inline _lua_Alloc(lua_getallocf)(lua_State* L, void** ud)
{
    return dyn_sol::api.lua_getallocf(L, ud);
}

inline void(lua_setuserdatadtor)(lua_State* L, int tag, _lua_Destructor dtor)
{
    return dyn_sol::api.lua_setuserdatadtor(L, tag, dtor);
}

inline _lua_Destructor(lua_getuserdatadtor)(lua_State* L, int tag)
{
    return dyn_sol::api.lua_getuserdatadtor(L, tag);
}

inline void(lua_setuserdatatag)(lua_State* L, int idx, int tag)
{
    return dyn_sol::api.lua_setuserdatatag(L, idx, tag);
}

inline int(lua_ref)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_ref(L, idx);
}

inline int(lua_unref)(lua_State* L, int ref)
{
    return dyn_sol::api.lua_unref(L, ref);
}

inline dyn_sol::lua_Callbacks*(lua_callbacks)(lua_State * L)
{
    return dyn_sol::api.lua_callbacks(L);
}

inline int(luaopen_base)(lua_State* L)
{
    return dyn_sol::api.luaopen_base(L);
}

inline int(luaopen_coroutine)(lua_State* L)
{
    return dyn_sol::api.luaopen_coroutine(L);
}

inline int(luaopen_table)(lua_State* L)
{
    return dyn_sol::api.luaopen_table(L);
}

inline int(luaopen_os)(lua_State* L)
{
    return dyn_sol::api.luaopen_os(L);
}

inline int(luaopen_string)(lua_State* L)
{
    return dyn_sol::api.luaopen_string(L);
}

inline int(luaopen_bit32)(lua_State* L)
{
    return dyn_sol::api.luaopen_bit32(L);
}

inline int(luaopen_bit)(lua_State* L)
{
    return dyn_sol::api.luaopen_bit32(L);
}

inline int(luaopen_buffer)(lua_State* L)
{
    return dyn_sol::api.luaopen_buffer(L);
}

inline int(luaopen_utf8)(lua_State* L)
{
    return dyn_sol::api.luaopen_utf8(L);
}

inline int(luaopen_class)(lua_State* L)
{
    return dyn_sol::api.luaopen_class(L);
}

inline int(luaopen_math)(lua_State* L)
{
    return dyn_sol::api.luaopen_math(L);
}

inline int(luaopen_debug)(lua_State* L)
{
    return dyn_sol::api.luaopen_debug(L);
}

inline int(luaopen_vector)(lua_State* L)
{
    return dyn_sol::api.luaopen_vector(L);
}

inline int(luaopen_integer)(lua_State* L)
{
    return dyn_sol::api.luaopen_integer(L);
}

inline void(luaL_openlibs)(lua_State* L)
{
    return dyn_sol::api.luaL_openlibs(L);
}

inline void(luaL_sandbox)(lua_State* L)
{
    return dyn_sol::api.luaL_sandbox(L);
}

inline void(luaL_sandboxthread)(lua_State* L)
{
    return dyn_sol::api.luaL_sandboxthread(L);
}

inline lua_State*(luaL_newstate)(void)
{
    return dyn_sol::api.luaL_newstate();
}

inline void(luaL_register)(lua_State* L, const char* libname, const luaL_Reg* l)
{
    return dyn_sol::api.luaL_register(L, libname, l);
}

inline int(luaL_getmetafield)(lua_State* L, int obj, const char* e)
{
    return dyn_sol::api.luaL_getmetafield(L, obj, e);
}

inline int(luaL_callmeta)(lua_State* L, int obj, const char* e)
{
    return dyn_sol::api.luaL_callmeta(L, obj, e);
}

inline void(luaL_typeerrorL)(lua_State* L, int narg, const char* tname)
{
    dyn_sol::api.luaL_typeerrorL(L, narg, tname);
    std::abort();
}

inline void(luaL_argerrorL)(lua_State* L, int numarg, const char* extramsg)
{
    dyn_sol::api.luaL_argerrorL(L, numarg, extramsg);
    std::abort();
}

inline void(luaL_errorL)(lua_State* L, const char* fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    dyn_sol::api.luaL_where(L, 1);
    dyn_sol::api.lua_pushvfstring(L, fmt, a);
    va_end(a);
    dyn_sol::api.lua_concat(L, 2);
    dyn_sol::api.lua_error(L);
    std::abort();
}

inline const char*(luaL_checklstring)(lua_State * L, int numArg, size_t* l)
{
    return dyn_sol::api.luaL_checklstring(L, numArg, l);
}

inline const char*(luaL_optlstring)(lua_State * L, int numArg, const char* def, size_t* l)
{
    return dyn_sol::api.luaL_optlstring(L, numArg, def, l);
}

inline _lua_Number(luaL_checknumber)(lua_State* L, int numArg)
{
    return dyn_sol::api.luaL_checknumber(L, numArg);
}

inline _lua_Number(luaL_optnumber)(lua_State* L, int nArg, _lua_Number def)
{
    return dyn_sol::api.luaL_optnumber(L, nArg, def);
}

inline _lua_Integer(luaL_checkinteger)(lua_State* L, int numArg)
{
    return dyn_sol::api.luaL_checkinteger(L, numArg);
}

inline _lua_Integer(luaL_optinteger)(lua_State* L, int nArg, _lua_Integer def)
{
    return dyn_sol::api.luaL_optinteger(L, nArg, def);
}

inline void(luaL_checkstack)(lua_State* L, int sz, const char* msg)
{
    return dyn_sol::api.luaL_checkstack(L, sz, msg);
}

inline void(luaL_checktype)(lua_State* L, int narg, int t)
{
    return dyn_sol::api.luaL_checktype(L, narg, t);
}

inline void(luaL_checkany)(lua_State* L, int narg)
{
    return dyn_sol::api.luaL_checkany(L, narg);
}

inline int(luaL_newmetatable)(lua_State* L, const char* tname)
{
    return dyn_sol::api.luaL_newmetatable(L, tname);
}

inline void*(luaL_checkudata)(lua_State * L, int ud, const char* tname)
{
    return dyn_sol::api.luaL_checkudata(L, ud, tname);
}

inline void(luaL_where)(lua_State* L, int lvl)
{
    return dyn_sol::api.luaL_where(L, lvl);
}

inline int(luaL_checkoption)(lua_State* L, int narg, const char* def, const char* const lst[])
{
    return dyn_sol::api.luaL_checkoption(L, narg, def, lst);
}

inline const char*(luaL_tolstring)(lua_State * L, int idx, size_t* len)
{
    return dyn_sol::api.luaL_tolstring(L, idx, len);
}

inline const char*(luaL_findtable)(lua_State * L, int idx, const char* fname, int szhint)
{
    return dyn_sol::api.luaL_findtable(L, idx, fname, szhint);
}

inline void(luaL_traceback)(lua_State* L, lua_State* L1, const char* msg, int level)
{
    return dyn_sol::api.luaL_traceback(L, L1, msg, level);
}

inline void(luaL_buffinit)(lua_State* L, luaL_Buffer* B)
{
    return dyn_sol::api.luaL_buffinit(L, B);
}

inline char*(luaL_prepbuffsize)(luaL_Buffer * B, size_t sz)
{
    return dyn_sol::api.luaL_prepbuffsize(B, sz);
}

inline void(luaL_addlstring)(luaL_Buffer* B, const char* s, size_t l)
{
    return dyn_sol::api.luaL_addlstring(B, s, l);
}

inline void(luaL_addvalue)(luaL_Buffer* B)
{
    return dyn_sol::api.luaL_addvalue(B);
}

inline void(luaL_pushresult)(luaL_Buffer* B)
{
    return dyn_sol::api.luaL_pushresult(B);
}

inline void(luaL_pushresultsize)(luaL_Buffer* B, size_t sz)
{
    return dyn_sol::api.luaL_pushresultsize(B, sz);
}

inline char*(luaL_buffinitsize)(lua_State * L, luaL_Buffer* B, size_t sz)
{
    return dyn_sol::api.luaL_buffinitsize(L, B, sz);
}

inline int(luaL_ref)(lua_State* L, int t)
{
    return dyn_sol::api.luaL_ref(L, t);
}

inline void(luaL_unref)(lua_State* L, int t, int ref)
{
    return dyn_sol::api.luaL_unref(L, t, ref);
}

inline int(luaL_loadstring)(lua_State* L, const char* s)
{
    return dyn_sol::api.luaL_loadstring(L, s);
}

inline int(luaL_loadbuffer)(lua_State* L, const char* buff, size_t sz, const char* name)
{
    return dyn_sol::api.luaL_loadbuffer(L, buff, sz, name);
}

inline int(luaL_loadbufferx)(lua_State* L, const char* buff, size_t sz, const char* name, const char* mode)
{
    return dyn_sol::api.luaL_loadbufferx(L, buff, sz, name, mode);
}

inline int(lua_load)(lua_State* L, _lua_Reader reader, void* dt, const char* chunkname)
{
    std::string data;
    for (;;)
    {
        size_t sz = 0;
        const char* chunk = reader(L, dt, &sz);
        if (!chunk || sz == 0)
            break;
        data.append(chunk, sz);
    }
    return dyn_sol::api.luaL_loadbuffer(L, data.data(), data.size(), chunkname);
}

inline int(lua_getinfo)(lua_State* L, int level, const char* what, struct lua_Debug* ar)
{
    return dyn_sol::api.lua_getinfo(L, level, what, ar);
}

inline const char*(lua_getupvalue)(lua_State * L, int funcindex, int n)
{
    return dyn_sol::api.lua_getupvalue(L, funcindex, n);
}

inline const char*(lua_setupvalue)(lua_State * L, int funcindex, int n)
{
    return dyn_sol::api.lua_setupvalue(L, funcindex, n);
}

    #elif defined(DYN_SOL_ENABLE)

using _lua_Number = dyn_sol::lua_Number;
using _lua_Integer = dyn_sol::lua_Integer;
using _lua_Alloc = dyn_sol::lua_Alloc;
using _lua_KContext = dyn_sol::lua_KContext;
using _lua_KFunction = dyn_sol::lua_KFunction;
using _lua_CFunction = dyn_sol::lua_CFunction;
using _lua_Writer = dyn_sol::lua_Writer;
using _lua_Reader = dyn_sol::lua_Reader;
using _luaJIT_profile_callback = dyn_sol::luaJIT_profile_callback;

        // State-management
        #if defined(DYN_SOL_USE_LUA55)
inline lua_State*(lua_newstate)(_lua_Alloc f, void* ud, unsigned seed)
{
    return dyn_sol::api.lua_newstate(f, ud, seed);
}

inline lua_State*(lua_newstate)(_lua_Alloc f, void* ud)
{
    return dyn_sol::api.lua_newstate(f, ud, dyn_sol::api.luaL_makeseed ? dyn_sol::api.luaL_makeseed(nullptr) : 0u);
}
        #else
inline lua_State*(lua_newstate)(_lua_Alloc f, void* ud)
{
    return dyn_sol::api.lua_newstate(f, ud);
}
        #endif
inline void(lua_close)(lua_State* L)
{
    return dyn_sol::api.lua_close(L);
}

inline lua_State*(lua_newthread)(lua_State * L)
{
    return dyn_sol::api.lua_newthread(L);
}

inline _lua_CFunction(lua_atpanic)(lua_State* L, _lua_CFunction panicf)
{
    return dyn_sol::api.lua_atpanic(L, panicf);
}

        // Basic stack manipulation
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
inline void(lua_remove)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_remove(L, idx);
}

inline void(lua_insert)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_insert(L, idx);
}

inline void(lua_replace)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_replace(L, idx);
}
        #else
inline int(lua_absindex)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_absindex(L, idx);
}
        #endif
inline int(lua_gettop)(lua_State* L)
{
    return dyn_sol::api.lua_gettop(L);
}

inline void(lua_settop)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_settop(L, idx);
}

inline void(lua_pushvalue)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_pushvalue(L, idx);
}
        #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
inline void(lua_rotate)(lua_State* L, int idx, int n)
{
    return dyn_sol::api.lua_rotate(L, idx, n);
}
        #endif
inline int(lua_checkstack)(lua_State* L, int sz)
{
    return dyn_sol::api.lua_checkstack(L, sz);
}

inline void(lua_xmove)(lua_State* from, lua_State* to, int n)
{
    return dyn_sol::api.lua_xmove(from, to, n);
}

// Type / predicate helpers
inline int(lua_isnumber)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_isnumber(L, idx);
}

inline int(lua_isstring)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_isstring(L, idx);
}

inline int(lua_iscfunction)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_iscfunction(L, idx);
}

inline int(lua_isuserdata)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_isuserdata(L, idx);
}

inline int(lua_type)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_type(L, idx);
}

inline const char*(lua_typename)(lua_State * L, int tp)
{
    return dyn_sol::api.lua_typename(L, tp);
}
        #if !defined(DYN_SOL_USE_LUA54)
inline int(lua_equal)(lua_State* L, int idx1, int idx2)
{
    return dyn_sol::api.lua_equal(L, idx1, idx2);
}

inline int(lua_lessthan)(lua_State* L, int idx1, int idx2)
{
    return dyn_sol::api.lua_lessthan(L, idx1, idx2);
}
        #endif
inline int(lua_rawequal)(lua_State* L, int idx1, int idx2)
{
    return dyn_sol::api.lua_rawequal(L, idx1, idx2);
}

        // Conversions
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
inline _lua_Number(lua_tonumber)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_tonumber(L, idx);
}

inline _lua_Integer(lua_tointeger)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_tointeger(L, idx);
}

inline size_t(lua_objlen)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_objlen(L, idx);
}
        #else
inline _lua_Number(lua_tonumberx)(lua_State* L, int idx, int* isnum)
{
    return dyn_sol::api.lua_tonumberx(L, idx, isnum);
}

inline _lua_Integer(lua_tointegerx)(lua_State* L, int idx, int* isnum)
{
    return dyn_sol::api.lua_tointegerx(L, idx, isnum);
}
            #if defined(DYN_SOL_USE_LUA54)
inline lua_Unsigned(lua_rawlen)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_rawlen(L, idx);
}
            #else
inline size_t(lua_rawlen)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_rawlen(L, idx);
}
            #endif
        #endif
inline int(lua_toboolean)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_toboolean(L, idx);
}

inline const char*(lua_tolstring)(lua_State * L, int idx, size_t* len)
{
    return dyn_sol::api.lua_tolstring(L, idx, len);
}

inline _lua_CFunction(lua_tocfunction)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_tocfunction(L, idx);
}

inline void*(lua_touserdata)(lua_State * L, int idx)
{
    return dyn_sol::api.lua_touserdata(L, idx);
}

inline lua_State*(lua_tothread)(lua_State * L, int idx)
{
    return dyn_sol::api.lua_tothread(L, idx);
}

inline const void*(lua_topointer)(lua_State * L, int idx)
{
    return dyn_sol::api.lua_topointer(L, idx);
}

// Push functions
inline void(lua_pushnil)(lua_State* L)
{
    return dyn_sol::api.lua_pushnil(L);
}

inline void(lua_pushnumber)(lua_State* L, _lua_Number n)
{
    return dyn_sol::api.lua_pushnumber(L, n);
}

inline void(lua_pushinteger)(lua_State* L, _lua_Integer n)
{
    return dyn_sol::api.lua_pushinteger(L, n);
}
        #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
inline const char*(lua_pushlstring)(lua_State * L, const char* s, size_t l)
{
    return dyn_sol::api.lua_pushlstring(L, s, l);
}

inline const char*(lua_pushstring)(lua_State * L, const char* s)
{
    return dyn_sol::api.lua_pushstring(L, s);
}
        #else
inline void(lua_pushlstring)(lua_State* L, const char* s, size_t l)
{
    return dyn_sol::api.lua_pushlstring(L, s, l);
}

inline void(lua_pushstring)(lua_State* L, const char* s)
{
    return dyn_sol::api.lua_pushstring(L, s);
}
        #endif
inline const char*(lua_pushvfstring)(lua_State * L, const char* fmt, va_list argp)
{
    return dyn_sol::api.lua_pushvfstring(L, fmt, argp);
}

inline const char*(lua_pushfstring)(lua_State * L, const char* fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    const char* r = dyn_sol::api.lua_pushvfstring(L, fmt, a);
    va_end(a);
    return r;
}

inline void(lua_pushcclosure)(lua_State* L, _lua_CFunction fn, int n)
{
    return dyn_sol::api.lua_pushcclosure(L, fn, n);
}

inline void(lua_pushboolean)(lua_State* L, int b)
{
    return dyn_sol::api.lua_pushboolean(L, b);
}

inline void(lua_pushlightuserdata)(lua_State* L, void* p)
{
    return dyn_sol::api.lua_pushlightuserdata(L, p);
}

inline int(lua_pushthread)(lua_State* L)
{
    return dyn_sol::api.lua_pushthread(L);
}

        // Get functions
        #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
inline int(lua_getglobal)(lua_State* L, const char* var)
{
    return dyn_sol::api.lua_getglobal(L, var);
}

inline int(lua_gettable)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_gettable(L, idx);
}

inline int(lua_getfield)(lua_State* L, int idx, const char* k)
{
    return dyn_sol::api.lua_getfield(L, idx, k);
}

inline int(lua_rawget)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_rawget(L, idx);
}

inline int(lua_rawgeti)(lua_State* L, int idx, _lua_Integer n)
{
    return dyn_sol::api.lua_rawgeti(L, idx, n);
}
        #else
            #if defined(DYN_SOL_USE_LUA52)
inline void(lua_getglobal)(lua_State* L, const char* var)
{
    return dyn_sol::api.lua_getglobal(L, var);
}
            #else
inline void(lua_getglobal)(lua_State* L, const char* var)
{
    return dyn_sol::api.lua_getfield(L, LUA_GLOBALSINDEX, var);
}
            #endif
inline void(lua_gettable)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_gettable(L, idx);
}

inline void(lua_getfield)(lua_State* L, int idx, const char* k)
{
    return dyn_sol::api.lua_getfield(L, idx, k);
}

inline void(lua_rawget)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_rawget(L, idx);
}

inline void(lua_rawgeti)(lua_State* L, int idx, int n)
{
    return dyn_sol::api.lua_rawgeti(L, idx, n);
}
        #endif
inline void(lua_createtable)(lua_State* L, int narr, int nrec)
{
    return dyn_sol::api.lua_createtable(L, narr, nrec);
}
        #if defined(DYN_SOL_USE_LUA54)
inline void*(lua_newuserdatauv)(lua_State * L, size_t sz, int nuvalue)
{
    return dyn_sol::api.lua_newuserdatauv(L, sz, nuvalue);
}
        #else
inline void*(lua_newuserdata)(lua_State * L, size_t sz)
{
    return dyn_sol::api.lua_newuserdata(L, sz);
}
        #endif
inline int(lua_getmetatable)(lua_State* L, int objindex)
{
    return dyn_sol::api.lua_getmetatable(L, objindex);
}
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
inline void(lua_getfenv)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_getfenv(L, idx);
}
        #endif

// Set functions
inline void(lua_settable)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_settable(L, idx);
}

inline void(lua_setfield)(lua_State* L, int idx, const char* k)
{
    return dyn_sol::api.lua_setfield(L, idx, k);
}

inline void(lua_rawset)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_rawset(L, idx);
}
        #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
inline void(lua_rawseti)(lua_State* L, int idx, _lua_Integer n)
{
    return dyn_sol::api.lua_rawseti(L, idx, n);
}
        #else
inline void(lua_rawseti)(lua_State* L, int idx, int n)
{
    return dyn_sol::api.lua_rawseti(L, idx, n);
}
        #endif
inline int(lua_setmetatable)(lua_State* L, int objindex)
{
    return dyn_sol::api.lua_setmetatable(L, objindex);
}
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
inline int(lua_setfenv)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_setfenv(L, idx);
}

inline void(lua_setglobal)(lua_State* L, const char* name)
{
    return dyn_sol::api.lua_setfield(L, LUA_GLOBALSINDEX, name);
}
        #else
inline void(lua_setglobal)(lua_State* L, const char* name)
{
    return dyn_sol::api.lua_setglobal(L, name);
}
        #endif

        // Call / protected call
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
inline void(lua_call)(lua_State* L, int nargs, int nresults)
{
    return dyn_sol::api.lua_call(L, nargs, nresults);
}

inline int(lua_pcall)(lua_State* L, int nargs, int nresults, int errfunc)
{
    return dyn_sol::api.lua_pcall(L, nargs, nresults, errfunc);
}

inline int(lua_cpcall)(lua_State* L, _lua_CFunction func, void* ud)
{
    return dyn_sol::api.lua_cpcall(L, func, ud);
}
        #else
inline void(lua_callk)(lua_State* L, int nargs, int nresults, _lua_KContext ctx, _lua_KFunction k)
{
    return dyn_sol::api.lua_callk(L, nargs, nresults, ctx, k);
}

inline int(lua_pcallk)(lua_State* L, int nargs, int nresults, int errfunc, _lua_KContext ctx, _lua_KFunction k)
{
    return dyn_sol::api.lua_pcallk(L, nargs, nresults, errfunc, ctx, k);
}
        #endif
        #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
inline int(lua_load)(lua_State* L, _lua_Reader reader, void* dt, const char* chunkname, const char* mode)
{
    return dyn_sol::api.lua_load(L, reader, dt, chunkname, mode);
}
        #else
inline int(lua_load)(lua_State* L, _lua_Reader reader, void* dt, const char* chunkname)
{
    return dyn_sol::api.lua_load(L, reader, dt, chunkname);
}
        #endif
        #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
inline int(lua_dump)(lua_State* L, _lua_Writer writer, void* data, int strip)
{
    return dyn_sol::api.lua_dump(L, writer, data, strip);
}
        #else
inline int(lua_dump)(lua_State* L, _lua_Writer writer, void* data)
{
    return dyn_sol::api.lua_dump(L, writer, data);
}
        #endif

// Coroutine helpers
inline int(lua_isyieldable)(lua_State* L)
{
    return dyn_sol::api.lua_isyieldable(L);
}
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
inline int(lua_yield)(lua_State* L, int nresults)
{
    return dyn_sol::api.lua_yield(L, nresults);
}
        #else
inline int(lua_yieldk)(lua_State* L, int nresults, _lua_KContext ctx, _lua_KFunction k)
{
    return dyn_sol::api.lua_yieldk(L, nresults, ctx, k);
}
        #endif
        #if defined(DYN_SOL_USE_LUA54)
inline int(lua_resume)(lua_State* L, lua_State* from, int narg, int* nresults)
{
    return dyn_sol::api.lua_resume(L, from, narg, nresults);
}
        #elif defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53)
inline int(lua_resume)(lua_State* L, lua_State* from, int narg)
{
    return dyn_sol::api.lua_resume(L, from, narg);
}
        #else
inline int(lua_resume)(lua_State* L, int narg)
{
    return dyn_sol::api.lua_resume(L, narg);
}
        #endif
inline int(lua_status)(lua_State* L)
{
    return dyn_sol::api.lua_status(L);
}

// Garbage collector
inline int(lua_gc)(lua_State* L, int what, int data)
{
    return dyn_sol::api.lua_gc(L, what, data);
}

// Miscellaneous
inline int(lua_error)(lua_State* L)
{
    return dyn_sol::api.lua_error(L);
}

inline int(lua_next)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_next(L, idx);
}

inline void(lua_concat)(lua_State* L, int n)
{
    return dyn_sol::api.lua_concat(L, n);
}

inline _lua_Alloc(lua_getallocf)(lua_State* L, void** ud)
{
    return dyn_sol::api.lua_getallocf(L, ud);
}

inline void(lua_setallocf)(lua_State* L, _lua_Alloc f, void* ud)
{
    return dyn_sol::api.lua_setallocf(L, f, ud);
}

// Libraries
inline int(luaopen_base)(lua_State* L)
{
    return dyn_sol::api.luaopen_base(L);
}

inline int(luaopen_table)(lua_State* L)
{
    return dyn_sol::api.luaopen_table(L);
}

inline int(luaopen_io)(lua_State* L)
{
    return dyn_sol::api.luaopen_io(L);
}

inline int(luaopen_os)(lua_State* L)
{
    return dyn_sol::api.luaopen_os(L);
}

inline int(luaopen_string)(lua_State* L)
{
    return dyn_sol::api.luaopen_string(L);
}

inline int(luaopen_math)(lua_State* L)
{
    return dyn_sol::api.luaopen_math(L);
}
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
inline int(luaopen_bit)(lua_State* L)
{
    return dyn_sol::api.luaopen_bit(L);
}
        #endif
inline int(luaopen_debug)(lua_State* L)
{
    return dyn_sol::api.luaopen_debug(L);
}

inline int(luaopen_package)(lua_State* L)
{
    return dyn_sol::api.luaopen_package(L);
}
        #if defined(DYN_SOL_USE_LUA55)
inline void(luaL_openselectedlibs)(lua_State* L, int load, int preload)
{
    return dyn_sol::api.luaL_openselectedlibs(L, load, preload);
}

inline void(luaL_openlibs)(lua_State* L)
{
    return dyn_sol::api.luaL_openselectedlibs(L, ~0, 0);
}
        #else
inline void(luaL_openlibs)(lua_State* L)
{
    return dyn_sol::api.luaL_openlibs(L);
}
        #endif

        // Auxillary
        #if !defined(DYN_SOL_USE_LUA54)
inline void(luaL_openlib)(lua_State* L, const char* libname, const luaL_Reg* l, int nup)
{
    return dyn_sol::api.luaL_openlib(L, libname, l, nup);
}
        #endif
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
inline void(luaL_register)(lua_State* L, const char* libname, const luaL_Reg* l)
{
    return dyn_sol::api.luaL_register(L, libname, l);
}

inline int(luaL_typerror)(lua_State* L, int narg, const char* tname)
{
    return dyn_sol::api.luaL_typerror(L, narg, tname);
}
        #endif
inline int(luaL_getmetafield)(lua_State* L, int obj, const char* e)
{
    return dyn_sol::api.luaL_getmetafield(L, obj, e);
}

inline int(luaL_callmeta)(lua_State* L, int obj, const char* e)
{
    return dyn_sol::api.luaL_callmeta(L, obj, e);
}

inline int(luaL_argerror)(lua_State* L, int numarg, const char* extramsg)
{
    return dyn_sol::api.luaL_argerror(L, numarg, extramsg);
}

inline const char*(luaL_checklstring)(lua_State * L, int numArg, size_t* l)
{
    return dyn_sol::api.luaL_checklstring(L, numArg, l);
}

inline const char*(luaL_optlstring)(lua_State * L, int numArg, const char* def, size_t* l)
{
    return dyn_sol::api.luaL_optlstring(L, numArg, def, l);
}

inline _lua_Number(luaL_checknumber)(lua_State* L, int numArg)
{
    return dyn_sol::api.luaL_checknumber(L, numArg);
}

inline _lua_Number(luaL_optnumber)(lua_State* L, int nArg, _lua_Number def)
{
    return dyn_sol::api.luaL_optnumber(L, nArg, def);
}

inline _lua_Integer(luaL_checkinteger)(lua_State* L, int numArg)
{
    return dyn_sol::api.luaL_checkinteger(L, numArg);
}

inline _lua_Integer(luaL_optinteger)(lua_State* L, int nArg, _lua_Integer def)
{
    return dyn_sol::api.luaL_optinteger(L, nArg, def);
}

inline void(luaL_checkstack)(lua_State* L, int sz, const char* msg)
{
    return dyn_sol::api.luaL_checkstack(L, sz, msg);
}

inline void(luaL_checktype)(lua_State* L, int narg, int t)
{
    return dyn_sol::api.luaL_checktype(L, narg, t);
}

inline void(luaL_checkany)(lua_State* L, int narg)
{
    return dyn_sol::api.luaL_checkany(L, narg);
}

inline int(luaL_newmetatable)(lua_State* L, const char* tname)
{
    return dyn_sol::api.luaL_newmetatable(L, tname);
}

inline void*(luaL_checkudata)(lua_State * L, int ud, const char* tname)
{
    return dyn_sol::api.luaL_checkudata(L, ud, tname);
}

inline void(luaL_where)(lua_State* L, int lvl)
{
    return dyn_sol::api.luaL_where(L, lvl);
}

inline int(luaL_error)(lua_State* L, const char* fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    dyn_sol::api.luaL_where(L, 1);
    dyn_sol::api.lua_pushvfstring(L, fmt, a);
    va_end(a);
    dyn_sol::api.lua_concat(L, 2);
    return dyn_sol::api.lua_error(L);
}

inline int(luaL_checkoption)(lua_State* L, int narg, const char* def, const char* const lst[])
{
    return dyn_sol::api.luaL_checkoption(L, narg, def, lst);
}

inline int(luaL_ref)(lua_State* L, int t)
{
    return dyn_sol::api.luaL_ref(L, t);
}

inline void(luaL_unref)(lua_State* L, int t, int ref)
{
    return dyn_sol::api.luaL_unref(L, t, ref);
}
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
inline int(luaL_loadfile)(lua_State* L, const char* filename)
{
    return dyn_sol::api.luaL_loadfile(L, filename);
}

inline int(luaL_loadbuffer)(lua_State* L, const char* buff, size_t sz, const char* name)
{
    return dyn_sol::api.luaL_loadbuffer(L, buff, sz, name);
}

inline const char*(luaL_findtable)(lua_State * L, int idx, const char* fname, int szhint)
{
    return dyn_sol::api.luaL_findtable(L, idx, fname, szhint);
}

inline char*(luaL_prepbuffer)(luaL_Buffer * B)
{
    return dyn_sol::api.luaL_prepbuffer(B);
}
        #else
inline int(luaL_loadbufferx)(lua_State* L, const char* buff, size_t sz, const char* name, const char* mode)
{
    return dyn_sol::api.luaL_loadbufferx(L, buff, sz, name, mode);
}
        #endif
inline int(luaL_loadstring)(lua_State* L, const char* s)
{
    return dyn_sol::api.luaL_loadstring(L, s);
}

inline lua_State*(luaL_newstate)(void)
{
    return dyn_sol::api.luaL_newstate();
}

inline const char*(luaL_gsub)(lua_State * L, const char* s, const char* p, const char* r)
{
    return dyn_sol::api.luaL_gsub(L, s, p, r);
}

inline void(luaL_buffinit)(lua_State* L, luaL_Buffer* B)
{
    return dyn_sol::api.luaL_buffinit(L, B);
}

inline void(luaL_addlstring)(luaL_Buffer* B, const char* s, size_t l)
{
    return dyn_sol::api.luaL_addlstring(B, s, l);
}

inline void(luaL_addstring)(luaL_Buffer* B, const char* s)
{
    return dyn_sol::api.luaL_addstring(B, s);
}

inline void(luaL_addvalue)(luaL_Buffer* B)
{
    return dyn_sol::api.luaL_addvalue(B);
}

inline void(luaL_pushresult)(luaL_Buffer* B)
{
    return dyn_sol::api.luaL_pushresult(B);
}

        // 5.2+ stack helpers
        #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
inline int(lua_compare)(lua_State* L, int idx1, int idx2, int op)
{
    return dyn_sol::api.lua_compare(L, idx1, idx2, op);
}

inline void(lua_len)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_len(L, idx);
}
            #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
inline int(lua_rawgetp)(lua_State* L, int idx, const void* p)
{
    return dyn_sol::api.lua_rawgetp(L, idx, p);
}
            #else
inline void(lua_rawgetp)(lua_State* L, int idx, const void* p)
{
    return dyn_sol::api.lua_rawgetp(L, idx, p);
}
            #endif
inline void(lua_rawsetp)(lua_State* L, int idx, const void* p)
{
    return dyn_sol::api.lua_rawsetp(L, idx, p);
}

inline void(lua_arith)(lua_State* L, int op)
{
    return dyn_sol::api.lua_arith(L, op);
}
            #if defined(DYN_SOL_USE_LUA54)
inline _lua_Number(lua_version)(lua_State* L)
{
    return dyn_sol::api.lua_version(L);
}
            #else
inline const _lua_Number*(lua_version)(lua_State * L)
{
    return dyn_sol::api.lua_version(L);
}
            #endif
        #endif

        // 5.3+ integer and numeric-index helpers
        #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
inline void(lua_copy)(lua_State* L, int fromidx, int toidx)
{
    return dyn_sol::api.lua_copy(L, fromidx, toidx);
}

inline int(lua_geti)(lua_State* L, int idx, _lua_Integer n)
{
    return dyn_sol::api.lua_geti(L, idx, n);
}

inline void(lua_seti)(lua_State* L, int idx, _lua_Integer n)
{
    return dyn_sol::api.lua_seti(L, idx, n);
}

inline int(lua_isinteger)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_isinteger(L, idx);
}
        #endif

        // User values
        #if defined(DYN_SOL_USE_LUA52)
inline void(lua_getuservalue)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_getuservalue(L, idx);
}

inline void(lua_setuservalue)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_setuservalue(L, idx);
}
        #elif defined(DYN_SOL_USE_LUA53)
inline int(lua_getuservalue)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_getuservalue(L, idx);
}

inline void(lua_setuservalue)(lua_State* L, int idx)
{
    return dyn_sol::api.lua_setuservalue(L, idx);
}
        #elif defined(DYN_SOL_USE_LUA54)
inline int(lua_getiuservalue)(lua_State* L, int idx, int n)
{
    return dyn_sol::api.lua_getiuservalue(L, idx, n);
}

inline int(lua_setiuservalue)(lua_State* L, int idx, int n)
{
    return dyn_sol::api.lua_setiuservalue(L, idx, n);
}
        #endif

// Debug / introspection
inline int(lua_getstack)(lua_State* L, int level, struct lua_Debug* ar)
{
    return dyn_sol::api.lua_getstack(L, level, ar);
}

inline int(lua_getinfo)(lua_State* L, const char* what, struct lua_Debug* ar)
{
    return dyn_sol::api.lua_getinfo(L, what, ar);
}

inline const char*(lua_getupvalue)(lua_State * L, int funcindex, int n)
{
    return dyn_sol::api.lua_getupvalue(L, funcindex, n);
}

inline const char*(lua_setupvalue)(lua_State * L, int funcindex, int n)
{
    return dyn_sol::api.lua_setupvalue(L, funcindex, n);
}

        // 5.2+ auxiliary-library helpers
        #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
inline void(luaL_setfuncs)(lua_State* L, const luaL_Reg* l, int nup)
{
    return dyn_sol::api.luaL_setfuncs(L, l, nup);
}

inline void(luaL_requiref)(lua_State* L, const char* modname, _lua_CFunction openf, int glb)
{
    return dyn_sol::api.luaL_requiref(L, modname, openf, glb);
}
            #if defined(DYN_SOL_USE_LUA52)
inline int(luaL_len)(lua_State* L, int idx)
{
    return dyn_sol::api.luaL_len(L, idx);
}
            #else
inline _lua_Integer(luaL_len)(lua_State* L, int idx)
{
    return dyn_sol::api.luaL_len(L, idx);
}
            #endif
inline const char*(luaL_tolstring)(lua_State * L, int idx, size_t* len)
{
    return dyn_sol::api.luaL_tolstring(L, idx, len);
}

inline void(luaL_setmetatable)(lua_State* L, const char* tname)
{
    return dyn_sol::api.luaL_setmetatable(L, tname);
}

inline void*(luaL_testudata)(lua_State * L, int ud, const char* tname)
{
    return dyn_sol::api.luaL_testudata(L, ud, tname);
}

inline int(luaL_loadfilex)(lua_State* L, const char* filename, const char* mode)
{
    return dyn_sol::api.luaL_loadfilex(L, filename, mode);
}

inline int(luaL_getsubtable)(lua_State* L, int idx, const char* fname)
{
    return dyn_sol::api.luaL_getsubtable(L, idx, fname);
}

inline void(luaL_traceback)(lua_State* L, lua_State* L1, const char* msg, int level)
{
    return dyn_sol::api.luaL_traceback(L, L1, msg, level);
}

inline char*(luaL_prepbuffsize)(luaL_Buffer * B, size_t sz)
{
    return dyn_sol::api.luaL_prepbuffsize(B, sz);
}

inline void(luaL_pushresultsize)(luaL_Buffer* B, size_t sz)
{
    return dyn_sol::api.luaL_pushresultsize(B, sz);
}

inline char*(luaL_buffinitsize)(lua_State * L, luaL_Buffer* B, size_t sz)
{
    return dyn_sol::api.luaL_buffinitsize(L, B, sz);
}

inline size_t(lua_stringtonumber)(lua_State* L, const char* s)
{
    return dyn_sol::api.lua_stringtonumber(L, s);
}
            #if defined(DYN_SOL_USE_LUA52)
inline void(luaL_checkversion_)(lua_State* L, _lua_Number ver)
{
    return dyn_sol::api.luaL_checkversion_(L, ver);
}
            #else
inline void(luaL_checkversion_)(lua_State* L, _lua_Number ver, size_t sz)
{
    return dyn_sol::api.luaL_checkversion_(L, ver, sz);
}
            #endif
        #endif

        // LuaJIT (2.1.0-beta3)
        #if defined(DYN_SOL_USE_LUAJIT)
inline int(luaopen_ffi)(lua_State* L)
{
    return dyn_sol::api.luaopen_ffi(L);
}

inline int(luaopen_jit)(lua_State* L)
{
    return dyn_sol::api.luaopen_jit(L);
}

inline int(luaJIT_setmode)(lua_State* L, int idx, int mode)
{
    return dyn_sol::api.luaJIT_setmode(L, idx, mode);
}

inline void(luaJIT_profile_start)(lua_State* L, const char* mode, _luaJIT_profile_callback cb, void* data)
{
    return dyn_sol::api.luaJIT_profile_start(L, mode, cb, data);
}

inline void(luaJIT_profile_stop)(lua_State* L)
{
    return dyn_sol::api.luaJIT_profile_stop(L);
}

inline const char*(luaJIT_profile_dumpstack)(lua_State * L, const char* fmt, int depth, size_t* len)
{
    return dyn_sol::api.luaJIT_profile_dumpstack(L, fmt, depth, len);
}
        #endif

    #endif

#endif
