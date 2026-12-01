---
title: "Crackdown 1's Lua 5.0.2 is built with LTCG and float numbers, unlike Crackdown 2's lua.lib"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 5, tokens: 20017 }
id: l-7609889e
scope: repo
status: active
src: agent
touches:
  - src/middleware/lua/README.md
  - tools/objdiff_map.txt
  - tools/tuflags.txt
  - tools/build.py
---

## Decided
- src/middleware/lua compiles as C under the normal LTCG flags: retail library functions inline lapi/lauxlib code across files (math_sin inlines lua_pushnumber; luaB_type inlines luaL_checkany, lua_type, lua_pushstring). All-LTCG matches 186 functions vs 156 with /GL-.
- LUA_NUMBER is float as in CD2 (retail has "%.5g", no "%.14g"); ldo.c and lstring.c keep -Ob1.
- lapi.c: luaA_index __forceinline and negindex __declspec(noinline) took lapi from 8 to 26 of 32 matched.
## Watch out
- negindex noinline costs lmathlib 2 and ltablib 6 matches compared with leaving it inlinable: inlining needs per-function tuning.
- Lua symbols are LTCG statics listed as "CIL module", so each needs a name ADDR line in tools/objdiff_map.txt.
- Up to ~12 Lua names come from instruction-shape similarity only; the reg-table and byte-match names are solid.
In the code: tools/tuflags.txt, tools/build.py (.c support, directory flags), src/middleware/lua/lapi.c
