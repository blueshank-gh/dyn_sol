#include "dyn_sol.hpp"

#include <sol/sol.hpp>

#include <iostream>
#include <string>

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        std::cerr << "usage: dyn_sol_basic <path-to-lua-library>\n";
        return 1;
    }

    std::string error;
    if (!dyn_sol::load_from_path(argv[1], &error))
    {
        std::cerr << "failed to bind Lua: " << error << '\n';
        return 1;
    }

    sol::state_view lua(luaL_newstate());
    lua.open_libraries(sol::lib::base);
    lua.script("print('hello from dynamic lua')");
    return 0;
}
