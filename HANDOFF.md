# Handoff (2026-12-07, session 103): build green, 5281 matched (build, +4), 11 new functional
- S103 cAmbientCrimeType.h (0x38 : cScriptHost): CanSpawnInstance/CreateInstance/DestroyInstance (inline Lua calls; DIFF because our Lua API is not inlined).
- S103 cAmbientCrimeManager.h/.cpp: static containers ms_InstanceInfos (vector 82E03CA0), ms_Instances (list 82E03CB0), ms_EndedInstanceInfos (list 82E03CBC), all eMem_AI. RegisterNewInstance + EndQueuedInstances MATCH; NewInstance, SetHasEnded, RetInstanceInfo done. Info record fields fixed: +0 type name, +0x1C instance name (key).
- S103 cInterestingObject.h (0x40): layout + script accessors from exposure 821FC380; deleting dtor 821FAE50 MATCH (objdiff_map entry, also 821F5090 now MATCH).
- AiTargetingScalars vector allocator fixed to eMem_AI (821F3F28).
- Blocked (docs/BLOCKED.md S103): EndInstance 821F8570, NotifyCustomEvent, OnEvent profiler, interesting-object ctors, mission base class at +0x1C.
- Next: cAmbientCrimeManager NewType/DeleteType 821F7EE8/821F7FE0, EndInstance (needs 821F81E0/821F75F0); or name the mission state base (vtable 82082440) and do cBaseMission.
- Deleting dtors (??_G) only diff when listed in tools/objdiff_map.txt (`tools/comdat_map.py <Class> N=ADDR`).
- Not committed, not ours: tools/xdk_fake_vs2005.ps1, .claude/CLAUDE.md, docs/REFERENCE.md, .trail/learnings deletions, deleted tools/{ourasm,callpairs,keysim,gen_classaccessors}.py, tools/scratch_gen/.
