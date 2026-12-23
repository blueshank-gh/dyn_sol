/*
    DYN-SOL - Direct link LuaU compatibility shims
*/

#pragma once

#if defined(DYN_SOL_DIRECT) && defined(DYN_SOL_USE_LUAU)

    #include <cstdarg>
    #include <cstdlib>
    #include <cstring>

    #undef lua_pushcclosure
    #undef lua_pushcfunction

inline void lua_pushcclosure(lua_State* L, lua_CFunction fn, int n)
{
    lua_pushcclosurek(L, fn, nullptr, n, nullptr);
}

inline void lua_pushcclosure(lua_State* L, lua_CFunction fn, const char* debugname, int n)
{
    lua_pushcclosurek(L, fn, debugname, n, nullptr);
}

inline void lua_pushcfunction(lua_State* L, lua_CFunction fn)
{
    lua_pushcclosurek(L, fn, nullptr, 0, nullptr);
}

inline int luaL_ref(lua_State* L, int t)
{
    if (lua_type(L, -1) == LUA_TNIL)
    {
        lua_settop(L, -2);
        return LUA_REFNIL;
    }
    t = lua_absindex(L, t);
    lua_rawgeti(L, t, 0);
    int ref = lua_tointegerx(L, -1, nullptr);
    lua_settop(L, -2);
    if (ref != 0)
    {
        lua_rawgeti(L, t, ref);
        lua_rawseti(L, t, 0);
    }
    else
    {
        ref = lua_objlen(L, t) + 1;
    }
    lua_rawseti(L, t, ref);
    return ref;
}

inline void luaL_unref(lua_State* L, int t, int ref)
{
    if (ref <= LUA_REFNIL)
        return;
    t = lua_absindex(L, t);
    lua_rawgeti(L, t, 0);
    lua_rawseti(L, t, ref);
    lua_pushinteger(L, ref);
    lua_rawseti(L, t, 0);
}

inline int luaL_loadbufferx(lua_State* L, const char* data, size_t size, const char* name, const char* mode)
{
    (void)mode;
    lua_CompileOptions options = {};
    options.optimizationLevel = 0;
    options.debugLevel = 1;
    size_t bytecode_size = 0;
    char* bytecode = luau_compile(data, size, &options, &bytecode_size);
    if (!bytecode)
    {
        lua_pushstring(L, "out of memory");
        return LUA_ERRMEM;
    }
    const int status = luau_load(L, name ? name : "=?", bytecode, bytecode_size, 0);
    std::free(bytecode);
    return status == 0 ? LUA_OK : LUA_ERRSYNTAX;
}

inline int luaL_loadbuffer(lua_State* L, const char* data, size_t size, const char* name)
{
    return luaL_loadbufferx(L, data, size, name, nullptr);
}

inline int luaL_loadstring(lua_State* L, const char* s)
{
    return luaL_loadbuffer(L, s, std::strlen(s), s);
}

#endif
