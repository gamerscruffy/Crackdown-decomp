# HANDOFF
Status 2026-12-11: green, 6131 match / 2767 diff. S169 uncommitted. Rules: real retail names only; never edit HandSmall files; advisor max 2/session (1 used).
Done S169: proto handlers (cSupplyEntryPoint, cCharacterPickup, cExplosivesSkillProfile 82541670), cCharacterPickup::InitFromPrototype (MATCH), raw-store Spawns: cSupplyEntryPoint, cTeleporterDoor, cWeaponCabinetDoor, cAgencyGaragePlatform (all functional, store scheduling differs), Dtor_8247D5A8; headers cSupplyEntryPoint.h, cCharacterPickup.h, cPhantomBody.h (cAITrigger.cpp uses it).
Next family: more raw-store Spawn/ctor bodies in other classes (recipe: cWeaponCabinetDoor.cpp SpawnFromPrototype; LinkMsgToEventHandler = 827102D0). Look for other `todo` ~200 B funcs calling 82523D70 or a class ctor then storing vtables.
Blocked (see docs/BLOCKED.md): 8247D698, 82488CD8, 82397BB0/82397C80, 82532788, 82533368, 82533430, 82533A48 (XUI), 8252A4F8 (cSlidingDoor Spawn), replay family 825361D0+ (no names).
Open: 8251B480 (cProp), 824428A0.
Build: compile_one, `python work/reg.py ADDR=Name` (no 0x), `python -I work/runbuild.py --all --update`; match >= 6130.
Git: .trail/learnings deletions, .claude/hooks/, SpawnClassAtMatrix.h predate this work (not mine); left uncommitted.
