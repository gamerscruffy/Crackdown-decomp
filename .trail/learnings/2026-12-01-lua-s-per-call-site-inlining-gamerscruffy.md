---
title: "Lua's per-call-site inlining in retail can't be reproduced; pin the call boundary that wins the most matches"
author: Gamerscruffy
date: 2026-12-01
branch: main
cost: { minutes: 45, tokens: 240875 }
id: l-832c39dc
scope: repo
status: active
src: agent
touches:
  - src/middleware/lua/lauxlib.c
  - HANDOFF.md
  - tools/anchors.txt
  - tools/callpairs.py
  - tools/build.py
---

## Decided
Retail CD1 Lua (LTCG) calls many small lapi/lauxlib/lundump helpers out of line. Marking them __declspec(noinline) was a net gain, measured with full `build.py --all` diffs: lua_pushlstring, lua_pushstring, luaL_checklstring, luaL_typerror, lua_setmetatable, lua_next, luaV_tonumber, emptybuffer, lparser next, LoadInt, ezgetc and others (see HANDOFF session 43).
Functions whose retail body has a caller's constant folded in (funcindex 1, writer, "__tostring") are LTCG-specialised. Opt them out in tools/anchors.txt with "-name".
Unmapped static functions: run tools/callpairs.py (pairs bl targets of same-size matched functions) and repeat until it's empty. Static names need lines in objdiff_map.txt, or pediff skips them. Exclude libcmt names (sprintf, feof, ...).

## Tried and ruled out
- Removing negindex noinline: 2075 -> 2057.
- lua_pushvalue noinline: -1 (luaB_tostring inlines it).
- lundump.c -Ob1: -3.
- luaX_token2str noinline: net 0.

## Watch out
Retail inlines lua_pushstring, luaL_checklstring and lua_pushvalue at some call sites and calls them at others, sometimes in the same file (liolib, getiofile, luaB_type). Those functions stay functional.
Retail has no out-of-line luaL_getmetafield (forceinline wrapper + getmetafield_aux) or luaD_growstack (forceinline). callalert's status test sits in aux_do.
