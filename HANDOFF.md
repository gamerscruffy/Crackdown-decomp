# HANDOFF
Status: build green, 6123 match (work/b39.log), uncommitted: ambient VFX, OnDetectedTargetPosition, ReadAndRetString, 3 RetNearest* methods, IsUpsideDown, AddDataToRegion, TerminateRace (it++ on std::list matched it), CreateTeam push_front, RetVehicleForJacking, RetCarriableStationaryProps, SpawnAITrigger (cAITrigger.h), 4 HandleAttributes (checkpoint, rooftop, pickup, explosion level, persistence), 3 cAiTargetObjectInfo::Calc*, 6 game-mode SpawnFromPrototype.
User rule: every function worked on must carry its real retail name. No new sub_ADDR free functions.
Next family: methods declared in headers with a `retail 8xxxxxxx` comment but still todo (`python -I work/hd.py` lists them by size). Left: cTimeTrialGame/cAITrigger SpawnFromPrototype (unmodelled singletons/base), cAiTargetObjectInfo/CharacterInfo virtuals 821F52D8..821F6A80.
Recipe: example cAmbientVFXManager::ReleaseAmbientVFX; static script functions can use the real class (factory line in retail = parameter count); methods only if the class uses multiple inheritance. Unnamed callees: PROVISIONAL declarations.
Build: `python -I work/runbuild.py --all --update`; compare MATCH sets with work/b39.log.
Older: XUI ctor/delete diffs; 142 libmatch relocation conflicts; AI::Spawn needs Vec3 by-value ABI; Chase/EquipItem near-misses.
