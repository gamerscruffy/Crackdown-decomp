# Handoff
- Build green: 14405 match, LNK 0. Working tree uncommitted (user commits).
- Done this session: Massive CRequest parsers; hkBoxShape Accept/GetSupportDistance/CastRayWithCollector (82954860 MATCH); hkTriangleShape_Accept_829575F0 (MATCH).
- Family recipe: shape "Accept" slot 0 = visitor vtbl[0](name,1,this); vtbl[5]() (see src/havok/shape/hkBoxShape.cpp). Register with FULL symbol name (Name_ADDR) or runbuild --fn finds nothing.
- Next: other shape tables' small slots in 82955xxx-82957xxx (todo list work/todo_scan_8295.txt); large Ttrc* raycasts (82954BC8/829558F8/829577B8) last.
- Blocked: buffered stream family 82954098..82954410 (no class name), see docs/BLOCKED.md.
- agy: from PowerShell in %TEMP%, `agy --model gemini-helium-low -p "<generic prompt + dump>"`; no project identifiers.
