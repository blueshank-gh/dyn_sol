# Third-party notices

DynSOL vendors the public headers of the Lua, LuaJIT, and Luau interpreters under `lua/` so the shim can provide matching prototypes for each supported ABI.
No Lua runtime is bundled and no Lua source is compiled.

## Lua

- Versions: 5.1.5, 5.2.4, 5.3.6, 5.4.8, 5.5.1
- License: MIT
- Upstream: https://www.lua.org/
- Copyright: Lua.org, PUC-Rio
- Headers: `lua/5.1/`, `lua/5.2/`, `lua/5.3/`, `lua/5.4/`, `lua/5.5/`
- License text: see the copyright notice at the end of each `lua.h`

## LuaJIT

- Version: 2.1.0-beta3
- License: MIT
- Upstream: https://luajit.org/
- Copyright: Mike Pall
- Headers: `lua/jit/`
- License text: see the copyright notice at the end of each header

## Luau

- Version: 0.750
- License: MIT
- Upstream: https://github.com/luau-lang/luau
- Copyright: Roblox Corporation and Lua.org, PUC-Rio
- Headers: `lua/luau/`
- License text: see the license notice at the top of each header

## sol2

sol2 is not vendored.
It is an optional dependency of the example and of any consumer that uses the shim.

- Upstream: https://github.com/ThePhD/sol2
- License: MIT
