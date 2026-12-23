/*
    DYN-SOL - Dynamic Lua ABI for SOL3
    Provides the indirection of indirect lua implementations to SOL3
*/

#if defined(DYN_SOL_USE_LUAU)
    #include "lua.h"
    #include "luacode.h"
    #include <cstdlib>
#endif

#include "dyn_sol_core.hpp"

#include <cstring>

#if defined(_WIN32) || defined(_WIN64)
    #include <tlhelp32.h>
#endif

namespace dyn_sol
{
    lua_api_table api = {};

#if defined(DYN_SOL_DIRECT)
    bool handle_from_path(const char*, std::string*)
    {
        return true;
    }

    bool handle_from_self(std::string*)
    {
        return true;
    }

    bool load_from_path(const char*, std::string*)
    {
        return true;
    }

    bool bind_to_handle(dyn_handle_t, std::string*)
    {
        return true;
    }

    void unload()
    {
    }

    bool is_loaded()
    {
        return true;
    }

    bool is_missing(std::string)
    {
        return false;
    }

    bool capability_check(std::string*)
    {
        return true;
    }

    std::vector<std::string> unresolved_symbols()
    {
        return {};
    }

    std::vector<std::string> unresolved_optional_symbols()
    {
        return {};
    }
#else
    static std::vector<std::string> g_missing_required;
    static std::vector<std::string> g_missing_optional;

    #if defined(DYN_SOL_USE_LUAU)
    static bool luau_is_bytecode(const char* data, size_t size)
    {
        if (!data || size < 3)
            return false;
        const unsigned char version = static_cast<unsigned char>(data[0]);
        if (version == 100)
            return true;
        if (version < 3 || version > 14)
            return false;
        if (version >= 4)
        {
            const unsigned char type_version = static_cast<unsigned char>(data[1]);
            if (type_version < 1 || type_version > 3)
                return false;
        }
        return true;
    }

    static int luau_load_error(lua_State* L, const char* message)
    {
        api.lua_pushlstring(L, message, std::strlen(message));
        return LUA_ERRSYNTAX;
    }

    static int luau_check_mode(lua_State* L, const char* mode, bool binary)
    {
        if (!mode)
            return LUA_OK;
        const char expected = binary ? 'b' : 't';
        if (std::strchr(mode, expected))
            return LUA_OK;
        return luau_load_error(L, "attempt to load a chunk with an incompatible mode");
    }

    static int luau_load_chunk(lua_State* L, const char* data, size_t size, const char* name, const char* mode)
    {
        if (!api.luau_load)
            return luau_load_error(L, "Luau VM does not export luau_load");
        const bool binary = luau_is_bytecode(data, size);
        const int mode_status = luau_check_mode(L, mode, binary);
        if (mode_status != LUA_OK)
            return mode_status;
        const char* chunkname = name ? name : "=?";
        if (binary)
        {
            const int status = api.luau_load(L, chunkname, data, size, 0);
            return status == 0 ? LUA_OK : LUA_ERRSYNTAX;
        }
        if (!api.luau_compile)
            return luau_load_error(L, "Luau compiler is not available (luau_compile was not exported)");
        lua_CompileOptions options = {};
        options.optimizationLevel = 0;
        options.debugLevel = 1;
        size_t bytecode_size = 0;
        char* bytecode = api.luau_compile(data, size, &options, &bytecode_size);
        if (!bytecode)
            return luau_load_error(L, "out of memory");
        const int status = api.luau_load(L, chunkname, bytecode, bytecode_size, 0);
        std::free(bytecode);
        return status == 0 ? LUA_OK : LUA_ERRSYNTAX;
    }

    static int luau_L_loadstring(lua_State* L, const char* s)
    {
        return luau_load_chunk(L, s, std::strlen(s), s, "t");
    }

    static int luau_L_loadbuffer(lua_State* L, const char* buff, size_t sz, const char* name)
    {
        return luau_load_chunk(L, buff, sz, name, nullptr);
    }

    static int luau_L_loadbufferx(lua_State* L, const char* buff, size_t sz, const char* name, const char* mode)
    {
        return luau_load_chunk(L, buff, sz, name, mode);
    }

    static int luau_L_ref(lua_State* L, int t)
    {
        if (api.lua_type(L, -1) == LUA_TNIL)
        {
            api.lua_settop(L, -2);
            return LUA_REFNIL;
        }
        t = api.lua_absindex(L, t);
        api.lua_rawgeti(L, t, 0);
        int ref = api.lua_tointegerx(L, -1, nullptr);
        api.lua_settop(L, -2);
        if (ref != 0)
        {
            api.lua_rawgeti(L, t, ref);
            api.lua_rawseti(L, t, 0);
        }
        else
        {
            ref = api.lua_objlen(L, t) + 1;
        }
        api.lua_rawseti(L, t, ref);
        return ref;
    }

    static void luau_L_unref(lua_State* L, int t, int ref)
    {
        if (ref <= LUA_REFNIL)
            return;
        t = api.lua_absindex(L, t);
        api.lua_rawgeti(L, t, 0);
        api.lua_rawseti(L, t, ref);
        api.lua_pushinteger(L, ref);
        api.lua_rawseti(L, t, 0);
    }

    static const char* luau_pushfstringL(lua_State* L, const char* fmt, ...)
    {
        va_list a;
        va_start(a, fmt);
        const char* result = api.lua_pushvfstring(L, fmt, a);
        va_end(a);
        return result;
    }

    static void luau_L_errorL(lua_State* L, const char* fmt, ...)
    {
        va_list a;
        va_start(a, fmt);
        api.luaL_where(L, 1);
        api.lua_pushvfstring(L, fmt, a);
        va_end(a);
        api.lua_concat(L, 2);
        api.lua_error(L);
    }
    #endif

    struct symbol_entry
    {
        const char* name;
        void** slot;
        bool required;
    };

    static void* resolve_symbol(dyn_handle_t handle, const char* name)
    {
    #if defined(_WIN32) || defined(_WIN64)
        return reinterpret_cast<void*>(GetProcAddress(handle, name));
    #else
        return dlsym(handle, name);
    #endif
    }

    static dyn_handle_t load_library_from_path(const char* path)
    {
    #if defined(_WIN32) || defined(_WIN64)
        return LoadLibraryA(path);
    #else
        return dlopen(path, RTLD_NOW | RTLD_GLOBAL);
    #endif
    }

    static const char* base_name_of(const char* path)
    {
        const char* base = path;
        for (const char* p = path; p && *p; ++p)
        {
            if (*p == '/' || *p == '\\')
                base = p + 1;
        }
        return base;
    }

    static dyn_handle_t handle_library_from_path(const char* path)
    {
    #if defined(_WIN32) || defined(_WIN64)
        HMODULE h = GetModuleHandleA(path);
        if (!h)
        {
            const char* base = base_name_of(path);
            if (base != path)
                h = GetModuleHandleA(base);
        }
        return h;
    #else
        dyn_handle_t h = dlopen(path, RTLD_LAZY);
        if (!h)
        {
            const char* base = base_name_of(path);
            if (base != path)
                h = dlopen(base, RTLD_LAZY);
        }
        return h;
    #endif
    }

    static dyn_handle_t handle_loaded_library(const char* name)
    {
    #if defined(_WIN32) || defined(_WIN64)
        return GetModuleHandleA(name);
    #elif defined(RTLD_NOLOAD)
        return dlopen(name, RTLD_NOW | RTLD_GLOBAL | RTLD_NOLOAD);
    #else
        (void)name;
        return NULL;
    #endif
    }

    static dyn_handle_t handle_library_self(void)
    {
    #if defined(_WIN32) || defined(_WIN64)
        HMODULE handle = NULL;
        GetModuleHandleExA(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)&handle_library_self, &handle);
        return handle;
    #else
        Dl_info info;
        if (dladdr((void*)&handle_library_self, &info) && info.dli_fname)
            return dlopen(info.dli_fname, RTLD_LAZY | RTLD_NOLOAD);
        return NULL;
    #endif
    }

    static bool exports_lua(dyn_handle_t handle)
    {
        return handle != NULL && resolve_symbol(handle, "lua_gettop") != nullptr && resolve_symbol(handle, "luaL_newstate") != nullptr;
    }

    static std::vector<symbol_entry> build_symbol_table(lua_api_table& t)
    {
        std::vector<symbol_entry> table;
        auto req = [&table](const char* name, void** slot) { table.push_back({ name, slot, true }); };
        auto opt = [&table](const char* name, void** slot) { table.push_back({ name, slot, false }); };

    #if defined(DYN_SOL_USE_LUAU)
        req("lua_newstate", reinterpret_cast<void**>(&t.lua_newstate));
        req("lua_close", reinterpret_cast<void**>(&t.lua_close));
        req("lua_newthread", reinterpret_cast<void**>(&t.lua_newthread));
        opt("lua_mainthread", reinterpret_cast<void**>(&t.lua_mainthread));
        opt("lua_resetthread", reinterpret_cast<void**>(&t.lua_resetthread));
        opt("lua_isthreadreset", reinterpret_cast<void**>(&t.lua_isthreadreset));

        req("lua_absindex", reinterpret_cast<void**>(&t.lua_absindex));
        req("lua_gettop", reinterpret_cast<void**>(&t.lua_gettop));
        req("lua_settop", reinterpret_cast<void**>(&t.lua_settop));
        req("lua_pushvalue", reinterpret_cast<void**>(&t.lua_pushvalue));
        req("lua_remove", reinterpret_cast<void**>(&t.lua_remove));
        req("lua_insert", reinterpret_cast<void**>(&t.lua_insert));
        req("lua_replace", reinterpret_cast<void**>(&t.lua_replace));
        req("lua_checkstack", reinterpret_cast<void**>(&t.lua_checkstack));
        req("lua_xmove", reinterpret_cast<void**>(&t.lua_xmove));

        req("lua_isnumber", reinterpret_cast<void**>(&t.lua_isnumber));
        req("lua_isstring", reinterpret_cast<void**>(&t.lua_isstring));
        req("lua_iscfunction", reinterpret_cast<void**>(&t.lua_iscfunction));
        req("lua_isuserdata", reinterpret_cast<void**>(&t.lua_isuserdata));
        req("lua_type", reinterpret_cast<void**>(&t.lua_type));
        req("lua_typename", reinterpret_cast<void**>(&t.lua_typename));
        req("lua_equal", reinterpret_cast<void**>(&t.lua_equal));
        req("lua_rawequal", reinterpret_cast<void**>(&t.lua_rawequal));
        req("lua_lessthan", reinterpret_cast<void**>(&t.lua_lessthan));

        req("lua_tonumberx", reinterpret_cast<void**>(&t.lua_tonumberx));
        req("lua_tointegerx", reinterpret_cast<void**>(&t.lua_tointegerx));
        req("lua_tounsignedx", reinterpret_cast<void**>(&t.lua_tounsignedx));
        req("lua_objlen", reinterpret_cast<void**>(&t.lua_objlen));
        req("lua_toboolean", reinterpret_cast<void**>(&t.lua_toboolean));
        req("lua_tolstring", reinterpret_cast<void**>(&t.lua_tolstring));
        req("lua_tocfunction", reinterpret_cast<void**>(&t.lua_tocfunction));
        req("lua_touserdata", reinterpret_cast<void**>(&t.lua_touserdata));
        req("lua_touserdatatagged", reinterpret_cast<void**>(&t.lua_touserdatatagged));
        opt("lua_tolightuserdatatagged", reinterpret_cast<void**>(&t.lua_tolightuserdatatagged));
        opt("lua_userdatatag", reinterpret_cast<void**>(&t.lua_userdatatag));
        req("lua_tothread", reinterpret_cast<void**>(&t.lua_tothread));
        req("lua_topointer", reinterpret_cast<void**>(&t.lua_topointer));
        opt("lua_tovector", reinterpret_cast<void**>(&t.lua_tovector));
        opt("lua_tobuffer", reinterpret_cast<void**>(&t.lua_tobuffer));

        req("lua_pushnil", reinterpret_cast<void**>(&t.lua_pushnil));
        req("lua_pushnumber", reinterpret_cast<void**>(&t.lua_pushnumber));
        req("lua_pushinteger", reinterpret_cast<void**>(&t.lua_pushinteger));
        req("lua_pushunsigned", reinterpret_cast<void**>(&t.lua_pushunsigned));
        req("lua_pushlstring", reinterpret_cast<void**>(&t.lua_pushlstring));
        req("lua_pushstring", reinterpret_cast<void**>(&t.lua_pushstring));
        req("lua_pushvfstring", reinterpret_cast<void**>(&t.lua_pushvfstring));
        req("lua_pushcclosurek", reinterpret_cast<void**>(&t.lua_pushcclosurek));
        req("lua_pushboolean", reinterpret_cast<void**>(&t.lua_pushboolean));
        req("lua_pushthread", reinterpret_cast<void**>(&t.lua_pushthread));
        req("lua_pushlightuserdatatagged", reinterpret_cast<void**>(&t.lua_pushlightuserdatatagged));
        opt("lua_pushvector", reinterpret_cast<void**>(&t.lua_pushvector));
        req("lua_newuserdatatagged", reinterpret_cast<void**>(&t.lua_newuserdatatagged));
        opt("lua_newuserdatadtor", reinterpret_cast<void**>(&t.lua_newuserdatadtor));
        opt("lua_newbuffer", reinterpret_cast<void**>(&t.lua_newbuffer));

        req("lua_gettable", reinterpret_cast<void**>(&t.lua_gettable));
        req("lua_getfield", reinterpret_cast<void**>(&t.lua_getfield));
        opt("lua_rawgetfield", reinterpret_cast<void**>(&t.lua_rawgetfield));
        req("lua_rawget", reinterpret_cast<void**>(&t.lua_rawget));
        req("lua_rawgeti", reinterpret_cast<void**>(&t.lua_rawgeti));
        opt("lua_rawgetptagged", reinterpret_cast<void**>(&t.lua_rawgetptagged));
        req("lua_createtable", reinterpret_cast<void**>(&t.lua_createtable));
        req("lua_getmetatable", reinterpret_cast<void**>(&t.lua_getmetatable));
        opt("lua_getfenv", reinterpret_cast<void**>(&t.lua_getfenv));

        req("lua_settable", reinterpret_cast<void**>(&t.lua_settable));
        req("lua_setfield", reinterpret_cast<void**>(&t.lua_setfield));
        opt("lua_rawsetfield", reinterpret_cast<void**>(&t.lua_rawsetfield));
        req("lua_rawset", reinterpret_cast<void**>(&t.lua_rawset));
        req("lua_rawseti", reinterpret_cast<void**>(&t.lua_rawseti));
        opt("lua_rawsetptagged", reinterpret_cast<void**>(&t.lua_rawsetptagged));
        req("lua_setmetatable", reinterpret_cast<void**>(&t.lua_setmetatable));
        opt("lua_setfenv", reinterpret_cast<void**>(&t.lua_setfenv));

        req("lua_call", reinterpret_cast<void**>(&t.lua_call));
        req("lua_pcall", reinterpret_cast<void**>(&t.lua_pcall));
        req("lua_cpcall", reinterpret_cast<void**>(&t.lua_cpcall));
        opt("lua_callyieldable", reinterpret_cast<void**>(&t.lua_callyieldable));
        opt("lua_pcallyieldable", reinterpret_cast<void**>(&t.lua_pcallyieldable));
        req("luau_load", reinterpret_cast<void**>(&t.luau_load));
        opt("luau_loadlazy", reinterpret_cast<void**>(&t.luau_loadlazy));
        opt("luau_compile", reinterpret_cast<void**>(&t.luau_compile));

        req("lua_yield", reinterpret_cast<void**>(&t.lua_yield));
        req("lua_resume", reinterpret_cast<void**>(&t.lua_resume));
        req("lua_status", reinterpret_cast<void**>(&t.lua_status));
        req("lua_isyieldable", reinterpret_cast<void**>(&t.lua_isyieldable));
        opt("lua_costatus", reinterpret_cast<void**>(&t.lua_costatus));

        req("lua_gc", reinterpret_cast<void**>(&t.lua_gc));

        req("lua_error", reinterpret_cast<void**>(&t.lua_error));
        req("lua_next", reinterpret_cast<void**>(&t.lua_next));
        req("lua_concat", reinterpret_cast<void**>(&t.lua_concat));
        req("lua_getallocf", reinterpret_cast<void**>(&t.lua_getallocf));
        req("lua_setuserdatadtor", reinterpret_cast<void**>(&t.lua_setuserdatadtor));
        opt("lua_getuserdatadtor", reinterpret_cast<void**>(&t.lua_getuserdatadtor));
        opt("lua_setuserdatatag", reinterpret_cast<void**>(&t.lua_setuserdatatag));
        req("lua_ref", reinterpret_cast<void**>(&t.lua_ref));
        req("lua_unref", reinterpret_cast<void**>(&t.lua_unref));
        req("lua_callbacks", reinterpret_cast<void**>(&t.lua_callbacks));

        opt("luaopen_base", reinterpret_cast<void**>(&t.luaopen_base));
        opt("luaopen_coroutine", reinterpret_cast<void**>(&t.luaopen_coroutine));
        opt("luaopen_table", reinterpret_cast<void**>(&t.luaopen_table));
        opt("luaopen_os", reinterpret_cast<void**>(&t.luaopen_os));
        opt("luaopen_string", reinterpret_cast<void**>(&t.luaopen_string));
        opt("luaopen_bit32", reinterpret_cast<void**>(&t.luaopen_bit32));
        opt("luaopen_buffer", reinterpret_cast<void**>(&t.luaopen_buffer));
        opt("luaopen_utf8", reinterpret_cast<void**>(&t.luaopen_utf8));
        opt("luaopen_class", reinterpret_cast<void**>(&t.luaopen_class));
        opt("luaopen_math", reinterpret_cast<void**>(&t.luaopen_math));
        opt("luaopen_debug", reinterpret_cast<void**>(&t.luaopen_debug));
        opt("luaopen_vector", reinterpret_cast<void**>(&t.luaopen_vector));
        opt("luaopen_integer", reinterpret_cast<void**>(&t.luaopen_integer));
        opt("luaL_openlibs", reinterpret_cast<void**>(&t.luaL_openlibs));
        opt("luaL_sandbox", reinterpret_cast<void**>(&t.luaL_sandbox));
        opt("luaL_sandboxthread", reinterpret_cast<void**>(&t.luaL_sandboxthread));

        req("luaL_newstate", reinterpret_cast<void**>(&t.luaL_newstate));
        req("luaL_register", reinterpret_cast<void**>(&t.luaL_register));
        req("luaL_getmetafield", reinterpret_cast<void**>(&t.luaL_getmetafield));
        opt("luaL_callmeta", reinterpret_cast<void**>(&t.luaL_callmeta));
        req("luaL_typeerrorL", reinterpret_cast<void**>(&t.luaL_typeerrorL));
        req("luaL_argerrorL", reinterpret_cast<void**>(&t.luaL_argerrorL));
        req("luaL_checklstring", reinterpret_cast<void**>(&t.luaL_checklstring));
        opt("luaL_optlstring", reinterpret_cast<void**>(&t.luaL_optlstring));
        req("luaL_checknumber", reinterpret_cast<void**>(&t.luaL_checknumber));
        opt("luaL_optnumber", reinterpret_cast<void**>(&t.luaL_optnumber));
        req("luaL_checkinteger", reinterpret_cast<void**>(&t.luaL_checkinteger));
        opt("luaL_optinteger", reinterpret_cast<void**>(&t.luaL_optinteger));
        req("luaL_checkstack", reinterpret_cast<void**>(&t.luaL_checkstack));
        req("luaL_checktype", reinterpret_cast<void**>(&t.luaL_checktype));
        opt("luaL_checkany", reinterpret_cast<void**>(&t.luaL_checkany));
        req("luaL_newmetatable", reinterpret_cast<void**>(&t.luaL_newmetatable));
        opt("luaL_checkudata", reinterpret_cast<void**>(&t.luaL_checkudata));
        req("luaL_where", reinterpret_cast<void**>(&t.luaL_where));
        opt("luaL_checkoption", reinterpret_cast<void**>(&t.luaL_checkoption));
        req("luaL_tolstring", reinterpret_cast<void**>(&t.luaL_tolstring));
        opt("luaL_findtable", reinterpret_cast<void**>(&t.luaL_findtable));
        opt("luaL_traceback", reinterpret_cast<void**>(&t.luaL_traceback));
        opt("luaL_buffinit", reinterpret_cast<void**>(&t.luaL_buffinit));
        opt("luaL_prepbuffsize", reinterpret_cast<void**>(&t.luaL_prepbuffsize));
        opt("luaL_addlstring", reinterpret_cast<void**>(&t.luaL_addlstring));
        opt("luaL_addvalue", reinterpret_cast<void**>(&t.luaL_addvalue));
        opt("luaL_pushresult", reinterpret_cast<void**>(&t.luaL_pushresult));
        opt("luaL_pushresultsize", reinterpret_cast<void**>(&t.luaL_pushresultsize));
        opt("luaL_buffinitsize", reinterpret_cast<void**>(&t.luaL_buffinitsize));

        opt("lua_getinfo", reinterpret_cast<void**>(&t.lua_getinfo));
        opt("lua_getupvalue", reinterpret_cast<void**>(&t.lua_getupvalue));
        opt("lua_setupvalue", reinterpret_cast<void**>(&t.lua_setupvalue));
    #else
        req("lua_newstate", reinterpret_cast<void**>(&t.lua_newstate));
        req("lua_close", reinterpret_cast<void**>(&t.lua_close));
        req("lua_newthread", reinterpret_cast<void**>(&t.lua_newthread));
        req("lua_atpanic", reinterpret_cast<void**>(&t.lua_atpanic));

        #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        opt("lua_absindex", reinterpret_cast<void**>(&t.lua_absindex));
        #endif
        req("lua_gettop", reinterpret_cast<void**>(&t.lua_gettop));
        req("lua_settop", reinterpret_cast<void**>(&t.lua_settop));
        req("lua_pushvalue", reinterpret_cast<void**>(&t.lua_pushvalue));
        #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        opt("lua_rotate", reinterpret_cast<void**>(&t.lua_rotate));
        #endif
        #if !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        opt("lua_remove", reinterpret_cast<void**>(&t.lua_remove));
        opt("lua_insert", reinterpret_cast<void**>(&t.lua_insert));
        opt("lua_replace", reinterpret_cast<void**>(&t.lua_replace));
        #endif
        req("lua_checkstack", reinterpret_cast<void**>(&t.lua_checkstack));
        req("lua_xmove", reinterpret_cast<void**>(&t.lua_xmove));

        req("lua_isnumber", reinterpret_cast<void**>(&t.lua_isnumber));
        req("lua_isstring", reinterpret_cast<void**>(&t.lua_isstring));
        req("lua_iscfunction", reinterpret_cast<void**>(&t.lua_iscfunction));
        req("lua_isuserdata", reinterpret_cast<void**>(&t.lua_isuserdata));
        req("lua_type", reinterpret_cast<void**>(&t.lua_type));
        req("lua_typename", reinterpret_cast<void**>(&t.lua_typename));
        #if !defined(DYN_SOL_USE_LUA54)
        opt("lua_equal", reinterpret_cast<void**>(&t.lua_equal));
        opt("lua_lessthan", reinterpret_cast<void**>(&t.lua_lessthan));
        #endif
        req("lua_rawequal", reinterpret_cast<void**>(&t.lua_rawequal));

        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        req("lua_tonumber", reinterpret_cast<void**>(&t.lua_tonumber));
        req("lua_tointeger", reinterpret_cast<void**>(&t.lua_tointeger));
        req("lua_objlen", reinterpret_cast<void**>(&t.lua_objlen));
        #else
        req("lua_tonumberx", reinterpret_cast<void**>(&t.lua_tonumberx));
        req("lua_tointegerx", reinterpret_cast<void**>(&t.lua_tointegerx));
        req("lua_rawlen", reinterpret_cast<void**>(&t.lua_rawlen));
        #endif
        req("lua_toboolean", reinterpret_cast<void**>(&t.lua_toboolean));
        req("lua_tolstring", reinterpret_cast<void**>(&t.lua_tolstring));
        req("lua_tocfunction", reinterpret_cast<void**>(&t.lua_tocfunction));
        req("lua_touserdata", reinterpret_cast<void**>(&t.lua_touserdata));
        req("lua_tothread", reinterpret_cast<void**>(&t.lua_tothread));
        req("lua_topointer", reinterpret_cast<void**>(&t.lua_topointer));

        req("lua_pushnil", reinterpret_cast<void**>(&t.lua_pushnil));
        req("lua_pushnumber", reinterpret_cast<void**>(&t.lua_pushnumber));
        req("lua_pushinteger", reinterpret_cast<void**>(&t.lua_pushinteger));
        req("lua_pushlstring", reinterpret_cast<void**>(&t.lua_pushlstring));
        req("lua_pushstring", reinterpret_cast<void**>(&t.lua_pushstring));
        req("lua_pushvfstring", reinterpret_cast<void**>(&t.lua_pushvfstring));
        req("lua_pushfstring", reinterpret_cast<void**>(&t.lua_pushfstring));
        req("lua_pushcclosure", reinterpret_cast<void**>(&t.lua_pushcclosure));
        req("lua_pushboolean", reinterpret_cast<void**>(&t.lua_pushboolean));
        req("lua_pushlightuserdata", reinterpret_cast<void**>(&t.lua_pushlightuserdata));
        req("lua_pushthread", reinterpret_cast<void**>(&t.lua_pushthread));

        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        // 5.1 and LuaJIT define lua_getglobal as a macro over lua_getfield.
        #else
        req("lua_getglobal", reinterpret_cast<void**>(&t.lua_getglobal));
        #endif
        req("lua_gettable", reinterpret_cast<void**>(&t.lua_gettable));
        req("lua_getfield", reinterpret_cast<void**>(&t.lua_getfield));
        req("lua_rawget", reinterpret_cast<void**>(&t.lua_rawget));
        req("lua_rawgeti", reinterpret_cast<void**>(&t.lua_rawgeti));
        req("lua_createtable", reinterpret_cast<void**>(&t.lua_createtable));
        #if defined(DYN_SOL_USE_LUA54)
        req("lua_newuserdatauv", reinterpret_cast<void**>(&t.lua_newuserdatauv));
        #else
        req("lua_newuserdata", reinterpret_cast<void**>(&t.lua_newuserdata));
        #endif
        req("lua_getmetatable", reinterpret_cast<void**>(&t.lua_getmetatable));
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        opt("lua_getfenv", reinterpret_cast<void**>(&t.lua_getfenv));
        #endif

        req("lua_settable", reinterpret_cast<void**>(&t.lua_settable));
        req("lua_setfield", reinterpret_cast<void**>(&t.lua_setfield));
        req("lua_rawset", reinterpret_cast<void**>(&t.lua_rawset));
        req("lua_rawseti", reinterpret_cast<void**>(&t.lua_rawseti));
        req("lua_setmetatable", reinterpret_cast<void**>(&t.lua_setmetatable));
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        opt("lua_setfenv", reinterpret_cast<void**>(&t.lua_setfenv));
        #endif
        #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        req("lua_setglobal", reinterpret_cast<void**>(&t.lua_setglobal));
        #endif

        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        req("lua_call", reinterpret_cast<void**>(&t.lua_call));
        req("lua_pcall", reinterpret_cast<void**>(&t.lua_pcall));
        opt("lua_cpcall", reinterpret_cast<void**>(&t.lua_cpcall));
        #else
        req("lua_callk", reinterpret_cast<void**>(&t.lua_callk));
        req("lua_pcallk", reinterpret_cast<void**>(&t.lua_pcallk));
        #endif
        req("lua_load", reinterpret_cast<void**>(&t.lua_load));
        opt("lua_dump", reinterpret_cast<void**>(&t.lua_dump));

        #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        opt("lua_isyieldable", reinterpret_cast<void**>(&t.lua_isyieldable));
        #endif
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        req("lua_yield", reinterpret_cast<void**>(&t.lua_yield));
        #else
        req("lua_yieldk", reinterpret_cast<void**>(&t.lua_yieldk));
        #endif
        opt("lua_resume", reinterpret_cast<void**>(&t.lua_resume));
        req("lua_status", reinterpret_cast<void**>(&t.lua_status));

        req("lua_gc", reinterpret_cast<void**>(&t.lua_gc));

        req("lua_error", reinterpret_cast<void**>(&t.lua_error));
        req("lua_next", reinterpret_cast<void**>(&t.lua_next));
        req("lua_concat", reinterpret_cast<void**>(&t.lua_concat));
        opt("lua_getallocf", reinterpret_cast<void**>(&t.lua_getallocf));
        opt("lua_setallocf", reinterpret_cast<void**>(&t.lua_setallocf));

        opt("luaopen_base", reinterpret_cast<void**>(&t.luaopen_base));
        opt("luaopen_table", reinterpret_cast<void**>(&t.luaopen_table));
        opt("luaopen_io", reinterpret_cast<void**>(&t.luaopen_io));
        opt("luaopen_os", reinterpret_cast<void**>(&t.luaopen_os));
        opt("luaopen_string", reinterpret_cast<void**>(&t.luaopen_string));
        opt("luaopen_math", reinterpret_cast<void**>(&t.luaopen_math));
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        opt("luaopen_bit", reinterpret_cast<void**>(&t.luaopen_bit));
        #endif
        opt("luaopen_debug", reinterpret_cast<void**>(&t.luaopen_debug));
        opt("luaopen_package", reinterpret_cast<void**>(&t.luaopen_package));
        #if defined(DYN_SOL_USE_LUA55)
        req("luaL_openselectedlibs", reinterpret_cast<void**>(&t.luaL_openselectedlibs));
        opt("luaL_makeseed", reinterpret_cast<void**>(&t.luaL_makeseed));
        #else
        opt("luaL_openlibs", reinterpret_cast<void**>(&t.luaL_openlibs));
        #endif

        #if !defined(DYN_SOL_USE_LUA54)
        opt("luaL_openlib", reinterpret_cast<void**>(&t.luaL_openlib));
        #endif
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        opt("luaL_register", reinterpret_cast<void**>(&t.luaL_register));
        opt("luaL_typerror", reinterpret_cast<void**>(&t.luaL_typerror));
        #endif
        req("luaL_getmetafield", reinterpret_cast<void**>(&t.luaL_getmetafield));
        opt("luaL_callmeta", reinterpret_cast<void**>(&t.luaL_callmeta));
        req("luaL_argerror", reinterpret_cast<void**>(&t.luaL_argerror));
        req("luaL_checklstring", reinterpret_cast<void**>(&t.luaL_checklstring));
        opt("luaL_optlstring", reinterpret_cast<void**>(&t.luaL_optlstring));
        req("luaL_checknumber", reinterpret_cast<void**>(&t.luaL_checknumber));
        opt("luaL_optnumber", reinterpret_cast<void**>(&t.luaL_optnumber));
        req("luaL_checkinteger", reinterpret_cast<void**>(&t.luaL_checkinteger));
        opt("luaL_optinteger", reinterpret_cast<void**>(&t.luaL_optinteger));
        req("luaL_checkstack", reinterpret_cast<void**>(&t.luaL_checkstack));
        req("luaL_checktype", reinterpret_cast<void**>(&t.luaL_checktype));
        opt("luaL_checkany", reinterpret_cast<void**>(&t.luaL_checkany));
        req("luaL_newmetatable", reinterpret_cast<void**>(&t.luaL_newmetatable));
        opt("luaL_checkudata", reinterpret_cast<void**>(&t.luaL_checkudata));
        req("luaL_where", reinterpret_cast<void**>(&t.luaL_where));
        opt("luaL_error", reinterpret_cast<void**>(&t.luaL_error));
        opt("luaL_checkoption", reinterpret_cast<void**>(&t.luaL_checkoption));
        req("luaL_ref", reinterpret_cast<void**>(&t.luaL_ref));
        req("luaL_unref", reinterpret_cast<void**>(&t.luaL_unref));
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        opt("luaL_loadfile", reinterpret_cast<void**>(&t.luaL_loadfile));
        opt("luaL_loadbuffer", reinterpret_cast<void**>(&t.luaL_loadbuffer));
        #endif
        req("luaL_loadstring", reinterpret_cast<void**>(&t.luaL_loadstring));
        #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        opt("luaL_loadbufferx", reinterpret_cast<void**>(&t.luaL_loadbufferx));
        #endif
        req("luaL_newstate", reinterpret_cast<void**>(&t.luaL_newstate));
        opt("luaL_gsub", reinterpret_cast<void**>(&t.luaL_gsub));
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        opt("luaL_findtable", reinterpret_cast<void**>(&t.luaL_findtable));
        #endif
        opt("luaL_buffinit", reinterpret_cast<void**>(&t.luaL_buffinit));
        #if !defined(DYN_SOL_USE_LUA52) && !defined(DYN_SOL_USE_LUA53) && !defined(DYN_SOL_USE_LUA54)
        opt("luaL_prepbuffer", reinterpret_cast<void**>(&t.luaL_prepbuffer));
        #endif
        opt("luaL_addlstring", reinterpret_cast<void**>(&t.luaL_addlstring));
        opt("luaL_addstring", reinterpret_cast<void**>(&t.luaL_addstring));
        opt("luaL_addvalue", reinterpret_cast<void**>(&t.luaL_addvalue));
        opt("luaL_pushresult", reinterpret_cast<void**>(&t.luaL_pushresult));

        #if defined(DYN_SOL_USE_LUAJIT)
        opt("luaopen_jit", reinterpret_cast<void**>(&t.luaopen_jit));
        opt("luaopen_ffi", reinterpret_cast<void**>(&t.luaopen_ffi));
        opt("luaJIT_setmode", reinterpret_cast<void**>(&t.luaJIT_setmode));
        opt("luaJIT_profile_start", reinterpret_cast<void**>(&t.luaJIT_profile_start));
        opt("luaJIT_profile_stop", reinterpret_cast<void**>(&t.luaJIT_profile_stop));
        opt("luaJIT_profile_dumpstack", reinterpret_cast<void**>(&t.luaJIT_profile_dumpstack));
        opt("LUAJIT_VERSION_SYM", reinterpret_cast<void**>(&t.LUAJIT_VERSION_SYM));
        #endif

        // 5.2+ stack helpers
        #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        req("lua_compare", reinterpret_cast<void**>(&t.lua_compare));
        req("lua_len", reinterpret_cast<void**>(&t.lua_len));
        req("lua_rawgetp", reinterpret_cast<void**>(&t.lua_rawgetp));
        req("lua_rawsetp", reinterpret_cast<void**>(&t.lua_rawsetp));
        opt("lua_arith", reinterpret_cast<void**>(&t.lua_arith));
        opt("lua_version", reinterpret_cast<void**>(&t.lua_version));
        #endif

        // 5.3+ integer and numeric-index helpers
        #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        req("lua_copy", reinterpret_cast<void**>(&t.lua_copy));
        req("lua_geti", reinterpret_cast<void**>(&t.lua_geti));
        req("lua_seti", reinterpret_cast<void**>(&t.lua_seti));
        req("lua_isinteger", reinterpret_cast<void**>(&t.lua_isinteger));
        #endif

        // User values
        #if defined(DYN_SOL_USE_LUA52)
        req("lua_getuservalue", reinterpret_cast<void**>(&t.lua_getuservalue));
        req("lua_setuservalue", reinterpret_cast<void**>(&t.lua_setuservalue));
        #elif defined(DYN_SOL_USE_LUA53)
        req("lua_getuservalue", reinterpret_cast<void**>(&t.lua_getuservalue));
        req("lua_setuservalue", reinterpret_cast<void**>(&t.lua_setuservalue));
        #elif defined(DYN_SOL_USE_LUA54)
        req("lua_getiuservalue", reinterpret_cast<void**>(&t.lua_getiuservalue));
        req("lua_setiuservalue", reinterpret_cast<void**>(&t.lua_setiuservalue));
        #endif

        // Debug / introspection
        opt("lua_getstack", reinterpret_cast<void**>(&t.lua_getstack));
        opt("lua_getinfo", reinterpret_cast<void**>(&t.lua_getinfo));
        opt("lua_getupvalue", reinterpret_cast<void**>(&t.lua_getupvalue));
        opt("lua_setupvalue", reinterpret_cast<void**>(&t.lua_setupvalue));

        // 5.2+ auxiliary-library helpers
        #if defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        req("luaL_setfuncs", reinterpret_cast<void**>(&t.luaL_setfuncs));
        req("luaL_requiref", reinterpret_cast<void**>(&t.luaL_requiref));
        req("luaL_len", reinterpret_cast<void**>(&t.luaL_len));
        req("luaL_tolstring", reinterpret_cast<void**>(&t.luaL_tolstring));
        req("luaL_setmetatable", reinterpret_cast<void**>(&t.luaL_setmetatable));
        req("luaL_testudata", reinterpret_cast<void**>(&t.luaL_testudata));
        req("luaL_loadfilex", reinterpret_cast<void**>(&t.luaL_loadfilex));
        req("luaL_getsubtable", reinterpret_cast<void**>(&t.luaL_getsubtable));
        opt("luaL_traceback", reinterpret_cast<void**>(&t.luaL_traceback));
        req("luaL_prepbuffsize", reinterpret_cast<void**>(&t.luaL_prepbuffsize));
        req("luaL_pushresultsize", reinterpret_cast<void**>(&t.luaL_pushresultsize));
        req("luaL_buffinitsize", reinterpret_cast<void**>(&t.luaL_buffinitsize));
            #if defined(DYN_SOL_USE_LUA53) || defined(DYN_SOL_USE_LUA54)
        req("lua_stringtonumber", reinterpret_cast<void**>(&t.lua_stringtonumber));
            #else
        opt("lua_stringtonumber", reinterpret_cast<void**>(&t.lua_stringtonumber));
            #endif
        opt("luaL_checkversion_", reinterpret_cast<void**>(&t.luaL_checkversion_));
        #endif
    #endif

        return table;
    }

    bool bind_to_handle(dyn_handle_t handle, std::string* out_error)
    {
        if (!handle)
        {
            if (out_error)
                *out_error = "null handle";
            return false;
        }

        api = {};
        g_missing_required.clear();
        g_missing_optional.clear();

        auto table = build_symbol_table(api);

        for (auto& p : table)
        {
            void* addr = resolve_symbol(handle, p.name);
            if (!addr && std::strcmp(p.name, "lua_resume") == 0)
            {
                addr = resolve_symbol(handle, "lua_resume_real");
            }
            *p.slot = addr;
            if (!addr)
            {
                if (p.required)
                {
                    g_missing_required.push_back(p.name);
                }
                else
                {
                    g_missing_optional.push_back(p.name);
                }
            }
        }

    #if defined(DYN_SOL_USE_LUAU)
        api.luaL_ref = &luau_L_ref;
        api.luaL_unref = &luau_L_unref;
        api.luaL_loadstring = &luau_L_loadstring;
        api.luaL_loadbuffer = &luau_L_loadbuffer;
        api.luaL_loadbufferx = &luau_L_loadbufferx;
        api.lua_pushfstringL = &luau_pushfstringL;
        api.luaL_errorL = &luau_L_errorL;
    #endif

        api.module_handle = handle;

        if (!api.lua_isyieldable)
        {
            api.lua_isyieldable = +[](lua_State*) -> int { return 0; };
        }

        bool ok = g_missing_required.empty();
        if (!ok && out_error)
        {
            std::string s = "Missing required Lua symbols: ";
            for (auto& m : g_missing_required)
                s += m + ", ";
            *out_error = s;
        }

        return ok;
    }

    static bool bind_host_handle(dyn_handle_t handle, dyn_handle_t self, std::string* out_error)
    {
        if (handle != NULL && handle != self && exports_lua(handle))
        {
            return bind_to_handle(handle, out_error);
        }
        return false;
    }

    bool handle_from_self(std::string* out_error)
    {
        dyn_handle_t self = handle_library_self();

    #if defined(_WIN32) || defined(_WIN64)
        if (bind_host_handle(GetModuleHandleA(NULL), self, out_error))
        {
            return true;
        }

        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, GetCurrentProcessId());
        if (snapshot != INVALID_HANDLE_VALUE)
        {
            MODULEENTRY32 entry = {};
            entry.dwSize = sizeof(entry);
            if (Module32First(snapshot, &entry))
            {
                do
                {
                    if (bind_host_handle(entry.hModule, self, out_error))
                    {
                        CloseHandle(snapshot);
                        return true;
                    }
                } while (Module32Next(snapshot, &entry));
            }
            CloseHandle(snapshot);
        }

        static const char* candidates[] = { "Luau.VM.dll", "Luau.dll",  "luau.dll",   "lua55.dll",      "lua5.5.dll",     "lua54.dll",
                                            "lua5.4.dll",  "lua53.dll", "lua5.3.dll", "lua52.dll",      "lua5.2.dll",     "lua51.dll",
                                            "lua5.1.dll",  "lua.dll",   "luajit.dll", "luajit-5.1.dll", "lua_shared.dll", "lua_shared_srv.dll" };
        for (const char* name : candidates)
        {
            if (bind_host_handle(handle_loaded_library(name), self, out_error))
            {
                return true;
            }
        }
    #else
        if (bind_host_handle(dlopen(NULL, RTLD_NOW | RTLD_GLOBAL), self, out_error))
        {
            return true;
        }

        static const char* candidates[] = { "libLuau.VM.so", "libLuau.so",     "libluau.so",        "liblua5.5.so.0",      "liblua5.5.so",
                                            "liblua55.so",   "liblua5.4.so.0", "liblua5.4.so",      "liblua54.so",         "liblua53.so",
                                            "liblua52.so",   "liblua51.so",    "liblua.so",         "libluajit-5.1.so.2",  "libluajit-5.1.so",
                                            "libluajit.so",  "lua_shared.so",  "lua_shared_srv.so", "lua_shared_client.so" };
        for (const char* name : candidates)
        {
            if (bind_host_handle(handle_loaded_library(name), self, out_error))
            {
                return true;
            }
        }
    #endif

        if (out_error)
        {
            *out_error = "no loaded module exports lua_gettop and luaL_newstate";
        }
        return false;
    }

    bool handle_from_path(const char* path, std::string* out_error)
    {
        dyn_handle_t h = handle_library_from_path(path);
        if (!h)
        {
            h = load_library_from_path(path);
        }
        if (!h)
        {
            if (out_error)
            {
    #if defined(_WIN32) || defined(_WIN64)
                DWORD err = GetLastError();
                *out_error = "could not locate or load " + std::string(path) + " (error " + std::to_string(err) + ")";
    #else
                const char* e = dlerror();
                *out_error = std::string("could not locate or load ") + path + ": " + (e ? e : "<unknown>");
    #endif
            }
            return false;
        }
        return bind_to_handle(h, out_error);
    }

    bool load_from_path(const char* path, std::string* out_error)
    {
        dyn_handle_t h = load_library_from_path(path);
        if (!h)
        {
            if (out_error)
            {
    #if defined(_WIN32) || defined(_WIN64)
                DWORD err = GetLastError();
                *out_error = "LoadLibrary failed with code " + std::to_string(err);
    #else
                const char* e = dlerror();
                *out_error = std::string("dlopen failed: ") + (e ? e : "<unknown>");
    #endif
            }
            return false;
        }
        return bind_to_handle(h, out_error);
    }

    void unload()
    {
        api = {};
        g_missing_required.clear();
        g_missing_optional.clear();
    }

    bool is_loaded()
    {
        return api.luaL_newstate != nullptr && api.lua_gettop != nullptr && api.lua_pushlstring != nullptr && api.lua_setfield != nullptr
            && api.lua_close != nullptr;
    }

    bool is_missing(std::string name)
    {
        auto table = build_symbol_table(api);
        for (auto& p : table)
        {
            if (name == p.name)
            {
                return *p.slot == nullptr;
            }
        }
        return false;
    }

    bool capability_check(std::string* out_error)
    {
        std::string reason;
        if (!g_missing_required.empty())
        {
            reason = "missing required symbols: ";
            for (auto& m : g_missing_required)
                reason += m + ", ";
        }

    #if defined(DYN_SOL_USE_LUAU)
        if (!api.lua_objlen)
            reason += "missing lua_objlen (Luau); ";
        if (!api.lua_newuserdatatagged)
            reason += "missing lua_newuserdatatagged (Luau); ";
        if (!api.luau_load)
            reason += "missing luau_load (Luau); ";
    #elif defined(DYN_SOL_USE_LUA55)
        if (!api.lua_rawlen)
            reason += "missing lua_rawlen (5.5); ";
        if (!api.lua_newuserdatauv)
            reason += "missing lua_newuserdatauv (5.5); ";
        if (!api.luaL_openselectedlibs)
            reason += "missing luaL_openselectedlibs (5.5); ";
    #elif defined(DYN_SOL_USE_LUA54)
        if (!api.lua_rawlen)
            reason += "missing lua_rawlen (5.4); ";
        if (!api.lua_newuserdatauv)
            reason += "missing lua_newuserdatauv (5.4); ";
    #elif defined(DYN_SOL_USE_LUA52) || defined(DYN_SOL_USE_LUA53)
        if (!api.lua_rawlen)
            reason += "missing lua_rawlen (5.2/5.3); ";
        if (!api.lua_newuserdata)
            reason += "missing lua_newuserdata (5.2/5.3); ";
    #else
        if (!api.lua_objlen)
            reason += "missing lua_objlen (5.1/LuaJIT); ";
        if (!api.lua_newuserdata)
            reason += "missing lua_newuserdata (5.1/LuaJIT); ";
        if (!api.lua_cpcall)
            reason += "missing lua_cpcall (5.1/LuaJIT); ";
    #endif

        if (!reason.empty())
        {
            if (out_error)
                *out_error = reason;
            return false;
        }
        return true;
    }

    std::vector<std::string> unresolved_symbols()
    {
        std::vector<std::string> out;
        auto table = build_symbol_table(api);
        for (auto& p : table)
        {
            if (!(*p.slot))
                out.push_back(p.name);
        }
        return out;
    }

    std::vector<std::string> unresolved_optional_symbols()
    {
        std::vector<std::string> out;
        auto table = build_symbol_table(api);
        for (auto& p : table)
        {
            if (!p.required && !(*p.slot))
                out.push_back(p.name);
        }
        return out;
    }
#endif
} // namespace dyn_sol
