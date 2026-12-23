# Handoff
Status: green build (14646 match / 4617 diff / 0 LNK). Session added cDebugPlayer Init/HandleEvent, 4 cPlayer funcs (82504098/825043E0/82504940/82504A18), startup.cpp (826A97C8), cScriptManager/cSockets/cSendMessageManager bits.
Triage of 82200000-82700000 is nearly exhausted: remaining todos are logged in docs/BLOCKED.md (unmodeled std::wstring/stream/cParser helpers, unnamed owners, >600 B).
Next family: model std::wstring/cString helpers (sub_8213C638/8213BFF8/82382308 family) - unblocks ST_cFile parser, cTrainingRouteData, XUIFE strings, startup.cpp 826A8940/826A8B68.
Tidy: address order in cVehicleDamageManager.cpp (4 funcs before 82349B30) and cActionManager.cpp (ResetActionState_822D9148); StraightLineThunks.cpp is on MIGRATE_ONLY.
Rules: only add to cBaseActionIF.cpp functions tied to cBaseActionIF; reg.py addresses without 0x; renaming/resigning a function needs all externs updated.
