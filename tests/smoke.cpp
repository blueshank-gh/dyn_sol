#include "dyn_sol.hpp"

#include <cstdio>
#include <cstring>
#include <string>

static int fail(const std::string& message)
{
    std::fprintf(stderr, "dyn_sol_smoke: %s\n", message.c_str());
    return 1;
}

static std::string stack_message(lua_State* L)
{
    const char* message = lua_tolstring(L, -1, nullptr);
    return message ? std::string(message) : std::string("<no message>");
}

int main(int argc, char** argv)
{
    if (argc < 2 || argv[1][0] == '\0')
    {
        std::fprintf(stderr, "usage: dyn_sol_smoke <path-to-lua-library>\n");
        return 77;
    }

    std::string error;
    if (!dyn_sol::load_from_path(argv[1], &error))
        return fail("load_from_path failed: " + error);

    if (!dyn_sol::is_loaded())
        return fail("is_loaded returned false");

    if (!dyn_sol::capability_check(&error))
        return fail("capability_check failed: " + error);

    lua_State* L = luaL_newstate();
    if (!L)
        return fail("luaL_newstate returned null");

    const char* chunk = "return 6 * 7, 'dyn' .. '_sol', #'abcd'";
    if (luaL_loadstring(L, chunk) != 0)
        return fail("luaL_loadstring failed: " + stack_message(L));

    if (lua_pcall(L, 0, 3, 0) != 0)
        return fail("lua_pcall failed: " + stack_message(L));

    if (lua_tonumber(L, -3) != 42.0)
        return fail("arithmetic result mismatch");

    size_t length = 0;
    const char* text = lua_tolstring(L, -2, &length);
    if (!text || length != 7 || std::strcmp(text, "dyn_sol") != 0)
        return fail("string result mismatch");

    if (lua_tointeger(L, -1) != 4)
        return fail("length result mismatch");

    lua_settop(L, 0);

    lua_createtable(L, 0, 1);
    lua_pushinteger(L, 7);
    lua_setfield(L, -2, "x");
    lua_getfield(L, -1, "x");
    if (lua_tointeger(L, -1) != 7)
        return fail("table round-trip mismatch");

    lua_settop(L, 0);
    lua_close(L);

    std::printf("dyn_sol_smoke: ok\n");
    return 0;
}
