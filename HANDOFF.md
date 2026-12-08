# Handoff (2026-12-08, session 120): build green, 5434 MATCH in last full build (tracker 5443 matched), 2785 functional
- AI event posts now match. The fix: an explicit `g_AIEventPool.Allocate` + `if (p) ::new (p) T(...)` + `Post(p)`, `__forceinline` event ctors, and noinline `cSmallBlockAllocator::Allocate` / `cScriptHost::Subscribe` (trail learning). New matches: cTeam::SetLeader, sAiTimer::Update, cScriptHost::Subscribe/NotifyCustomEvent (new cCustomEvent.h, AIE_CUSTOM), factories 821FA540/821E85C8, exposures 821F9300/8255CC48.
- The other rewritten event sites (cAiTargetInfo::Update*Info, cTeam::RemoveEntity/RemoveEnemy, cProximityCheck::Update) are still DIFF: diff them next, since the event part should now be right.
- Next: the 0x60-byte NPC events, out-of-line ctors 82140388/498/568/638 (AIE 131..134, vtables 8207C23C/60/84/A8): derive from cTeamEntityEvent, add a w=1 position at +0x50 (RetScriptPosition 82149170), deleting dtor 82484658. Don't force-inline these ctors. 82140298 is a similar 208-byte ctor.
- Possibly flaky DIFFs seen in one --all run: RemoveCommand, ~cThreadManager, cLocalPlayer ctor, LoadPlayerChunk, cParticleEffectResource ctor (no changed headers involved). Recheck after the next full build.
- DIFF: 821C2300 (756/772): CacheRoute/CachePatrolRoute and RetRoute/RetPatrolRoute bind one function each.
- Blocked: cScriptHost::OnEvent 8255D010 and the AI time-budget singleton 82A13D68 (docs/BLOCKED.md).
- Use work/runbuild.py, never tools/build.py directly. Don't edit functions.csv while an --update build runs.
