# HANDOFF
Status 2026-12-12: green (10012 match, 9860 marked), committed. Rules: real names only; never edit HandSmall files; advisor max 2/session.
Done: cAnimationProfile + cProfileData* parsers; attribute handlers (props, pickups, trainer, player start, strength/character/car damage/particle/test renderer profiles); 7 MakeNew.
Recipe: `python -I work/gen_member.py ADDR Class`, then work/merge_gm.py, compile_one, reg.py. Handlers left: `python -I work/todo_h.py` (cRagdoll/cGenChar need modelling).
Next (game): cPopulationZone::MakeNew 826A3180, cTrafficSpawnPoint::MakeNew 82134008; audio 8226F000-8227A000 is mostly update code.
Next (libs): ~1000 lib-identical funcs unmarked (d3dx9 240, xhv 172, xuirun 169, xaudio 87); src/xdk manifests, work/lib*.py.
Build: `python -I work/runbuild.py --all --update`; match >= 10012.
