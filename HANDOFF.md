# HANDOFF
Status 2026-12-12: green (10010 match in build), committed, not pushed. Rules: real names only; never edit HandSmall files; advisor max 2/session.
Done: XDK library objects linked via src/xdk manifests (work/lib*.py). Audio family: base/emitter/landvehicle/pointlist/system HandleAttributes; engine/wheels/landvehicle/emitter/pointlist ctors, all functional.
Next (libs): ~1000 lib-identical funcs still unmarked (d3dx9 240, xhv 172, xuirun 169, xaudio 87).
Next (game family: audio profiles): remaining todo >=200B in 8226F000-8227A000 is mostly update code; 82278FB0/8226F5A8 need a virtual-dtor model; 8226F7A0 has no name evidence.
Recipe: cursor handler as cAudioLandVehicleProfile.cpp; compile_one, `python work/reg.py ADDR=Name`, `python -I work/runbuild.py --all --update`; match >= 10010.
