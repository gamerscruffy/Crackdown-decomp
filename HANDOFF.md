# Handoff (2026-12-08, session 119): build green, 5426 MATCH in last full build (tracker 5435 matched), 2788 functional
- Exposure layout: helpers in script/exposure/cFunctorFactory.h, stand-ins in script/ExposedStandIns.h. cGameBase's 82394C18 and cNonGameBase's 82398350 moved to their owner .cpp files (both still MATCH); `python -I work/exposure_owners.py [ADDR]` lists owner evidence (address neighbours, named targets, vcall thunks) for the rest.
- 31 script method exposures: 30 MATCH, incl. cGameBase's 82394C18/82398350 (RetUniqueID needs a 0x18 this-adjustor stand-in). New generic `CreateMethodAt<LINE, C>` helper for unmodelled cFunctorFactory.h lines (0x50/0x5C/0x68/0x76/0x94).
- `python -I work/genexpose.py ADDR [--apply]` generates an exposure from its Ghidra C (stand-ins + body); then reg + build. Fails loudly on adjustors / missing factories.
- DIFF: 821C2300 (756/772): CacheRoute/CachePatrolRoute and RetRoute/RetPatrolRoute bind one function each; try a single member per address.
- Next: apply staged `work/s119_fac.py` (MakeFunctor_821FA540, "NotifyCustomEvent" name folded), declare ExposeNewBoundCall in cExposeManager.h, then generate 821F9300 / 8255CC48.
- Full-build results vary run to run: ~9-14 matched functions (Lua API, FunMalloc, cFile, functor factories) DIFF in one --all run and MATCH in the next (`--fn` matches). Not caused by a specific edit; see trail learning.
- cGameBase +0x184 renamed m_nAudioHandle. Blocked: ~cGameBase 82395F48 (needs 82257BE0 audio release), 82397C80 (see docs/BLOCKED.md).
- Use work/runbuild.py, never tools/build.py directly.
