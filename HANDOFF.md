# HANDOFF (S131)
- Build green: 5507 MATCH (`work/build_s131.log`). New: cMissionSaveIF::OnLoad/OnSave (82200720/822007A0). cMission/cBaseMission now real classes (cBaseMission.h, cMission.h; filler removed).
- Near-misses (functional, not matched): cMission::cMission 82201230 (17 words), cMission::OnLoad/OnSave 822018A8/82201908 (22 words, frame 0x90 vs ours 0x80-ish: stack/arg local). Diff with `work/runbuild.py --fn X --diff`.
- Layout map in docs/BLOCKED.md (cMission/cBaseMission MAP): cBaseMission ctor 821FF868 (todo, called extern), IF2 at +0x1C (OnCompress 82200588/Uncompress 82200680 base), spawn-info 0x70 obj ctor 82202B30, AddSpawnInfo 82201E78. cMission OnCompress/OnUncompress 82201968/82201A78 next.
- Blocked: StaticInit_PartNames_* (anchor +0xbc vs +0xac, many layouts tried), cActionManager 82300AD8, HUD_cConfig getters 82404E18+.
- WATCH OUT: `python work/runbuild.py`; reg.py takes `ADDR=Name` without 0x. runbuild --diff hides d-form displacement diffs. Never grep orig/. HandSmall: migrate-only.
