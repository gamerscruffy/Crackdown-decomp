# Handoff (2026-12-01, session 45: script expose, small start)
- STATUS: 2186 matched (+ExposeGetVector3, cExposeObject ctor 82564DB0, ExposeNewBoundCall 82564970, ExposeInvokeSlot3 82564D70, ExposeRegisterSecond 82561608), functional: cExposeManager::Instance 825608A8 (164/168), ExposePushObject 82560B30 (116/92). No regressions.
- New file src/shared/script/cExposeManager.cpp: manager = two polymorphic registry bases (+0x00 / +0x430, 256 slots each) + third inline registry at +0x850.
- Lua glue that calls lua_type/lua_touserdata/lua_tonumber from NEW C++ code (82560EB8/F20/F88 userdata readers, 825613F0 GetNumberField, 82561480, 825611D0) regresses
  luaH_new + luaF_findupval (LTCG inline budget shifts). luaF_findupval fixed by inline_depth(0) in lfunc.c; luaH_new can't be (depth0=136B, 1+=276B, retail 160B).
  Those readers were removed from the build; retry after solving luaH_new (retail inlines luaC_link only, keeps luaM_malloc out of line).
- Static-init groups 82AFC0E8..82B60000 (~1250 fns, 12 shapes): all blocked on their owning TUs (std::map statics, string tables, expose registrars); write TUs, not generators.
- Next: finish cExposeManager (Instance +4 bytes, dtors 82560628/82561668/825616D0 = fixed 256-slot vector clear), then 82560008 traceback, 560320/5603A0 Lua allocator glue.
