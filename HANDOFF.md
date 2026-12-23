# Handoff (2026-12-22)
- Build: 14640 match / 4570 diff, 0 LNK; 13319 marked matched. Uncommitted cBaseActionIF.cpp migration explains match-count drift vs older notes.
- This session (functional): sub_8215AF78 (cInfo), XL_cSession_Refresh_8241D068, AudioPlatform_SetTransform_8225A828 + ~12 AudioPlatform fns, Activity IsPositionInsideExcept/DestroySlots, CrowdPhysicsManager_PlaneCheck_823434E8 + DeletingDtor_82342DB0, plus HUD/Audio/Activity/Nav items. ~60 functions logged in docs/BLOCKED.md (owner class unnamed).
- Next family: name classes first via vtables (work/findptr.py ADDR): GameManager subclass (8238xxxx), GOM manager 823921D8, XL virtual-base objects (8241xxxx), vehicle damage block (82348xxx); then STL templates (wstring _Copy, std::_Tree).
- Recipe: tools/dis.py 0xADDR N > work/d_x.txt -> write in owner .cpp -> python -I tools/compile_one.py <file> -> python work/reg.py ADDR=Name (no 0x) -> one work/runbuild.py --all --update per batch (check free RAM first).
