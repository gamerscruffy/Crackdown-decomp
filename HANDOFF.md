# HANDOFF
Status 2026-12-12: green, 9867 matched in functions.csv; committed. Rules: real names only; never edit HandSmall files; advisor max 2/session.
Done: XDK library objects linked via src/xdk/<lib>/<obj>.cpp manifests (work/libscan.py, libplace.py, libfix.py, liboff.py); learning in .trail has the why. xhv/xonline/xstorage etc. also hand-decompiled.
Next (libs): ~1000 lib-identical funcs still unmarked (d3dx9 240, xhv 172, xuirun 169, xaudio 87): colliding objects, ambiguous names, or targets differ.
Next (game): cString helpers are matched, so write cAudioBaseProfile handler 8226F648 (in cAudioBaseProfile.cpp; cursor recipe as cAudioHornProfile.cpp, assign name to +0x3C), then cAudioEngineProfile ctor 82272AD0.
Build: compile_one; `python work/reg.py ADDR=Name` (no 0x); `python -I work/runbuild.py --all --update`; match >= 10010. A hook blocks file deletion.
