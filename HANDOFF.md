# Handoff (2026-12-22)
- Green build: 14655 match / 4805 diff, 0 LNK (work/build_rs.txt); 13389 matched, 4907 functional, 10163 todo.
- Done: cWater, HUD_cMap/HUD_cImage, cAllocatorInstances, plus AI/audio/net/Havok/zlib/Lua pieces from earlier this session.
- Cheap owner-evidenced `todo` pool is nearly exhausted; the rest are blocked by cMemoryBlock dtors, STL temporaries, XUI, VMX, Havok 8295xxxx or unmodeled classes (docs/BLOCKED.md).
- Next family: model a class header first (cMissionManager ctor 822024E8; cBaseActionIF states 82312548) or STL templates (std::_Tree<wstring> for 825F99A8 + 7 callers, ios_base 82188E40). Leftover HUD list: work/todo_hud2.txt (823DDAE0, 823F51C0, 823D1838, 823E91B8, 823FFFC0, 823D7960).
- Recipe: tools/dis.py 0xADDR N > work/d_x.txt -> write in owner .cpp -> python -I tools/compile_one.py <file> -> python work/reg.py ADDR=Name -> one work/runbuild.py --all --update per batch.
