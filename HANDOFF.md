# HANDOFF
Status 2026-12-11: S166 committed; green, 6130 match (work/b71.log).
User rules: real retail names only; never edit HandSmall files (read or migrate only).
Done: cWorldManager/cHUDSettings handlers (HUD global names unchecked vs CD2); 24 XUI header inlines in src/xui/ (verify with work/xuicmp.py; build skips CIL-module symbols).
Next family: script methods still todo (script/ExposedStandIns.h; docs/BLOCKED.md). object+0x34 slot 1 call = IsA(); owner = StaticCreateClass preceding the ExposeMethods_ADDR address.
Recipe: cNonGameBase::IsInsideAnyActivityVolume; add to owner class, keep exposure stand-in, compile_one, work/reg.py ADDR=Name (no 0x).
Script methods are mostly blocked on unnamed callees (work/scriptscan.py lists them; name column can be off by one).
Also: work/inlscan.py (XDK inlines; slow, run in background), work/hcases.py (handler cases); model cZone base chain (unblocks cPopulationZone); handler candidates via work/screen.py.
Build: `python -I work/runbuild.py --all --update`; match total must stay >= 6130.
