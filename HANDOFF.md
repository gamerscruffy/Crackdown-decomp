# Handoff (2026-12-08, session 121): build green, 5448 MATCH in build (+7), README 5457 matched
- MATCH now: cFriendlyFire/cHeardSuspiciousSound/cAttacked/cEnemyDetectedEvent ctors, new cInterestingObjectEvent (82140298), cObjectApproachingEvent (8213FFB0), cEjectedFromVehicleEvent (821401A8).
- Key fix (trail learning l-1b65d1b9): out-of-line event ctors store the final vtables before linking safe pointers, so those safe pointers must be members of the concrete class (cNPCEvent base removed). cTeamEntityEvent still keeps m_pEntity in its base and probably needs the same change.
- cObjectApproachingEvent deleting dtor 821400C0 functional: retail inlines member dtors; __forceinline virtual dtor made it worse (256 vs 228). Mapped in objdiff_map.txt.
- Next event: vtable 8207C188 (RetScriptTypeRegistration 82140268, HasSource 82140458), ctor not found yet; 82140718 (float at +0x40, vtable 8207C2F8), 821407C8.
- Callers 82154B10/82154C00 (post interesting-object events) sit in an unmodeled AI character vtable 8207B990/8207BBB0.
- cTeam::RemoveEntity/RemoveEnemy pool-allocator inlining still unresolved. Blocked: 8255D010, 82A13D68 (docs/BLOCKED.md).
- Use work/runbuild.py, never tools/build.py directly. Don't edit functions.csv while an --update build runs.
