# HANDOFF (2026-12-22)
Build green: 14543 match / 3926 diff, 13221 marked matched. Committed, not pushed.
Done: console commands (todo: playback 82534740, 8256F640), Live session/search/stats/dtors/refptr containers.
Next family: small Live functions 0x82436C00-0x8245C000 (`python -I tools/todo.py LO HI`):
824412B8 (stat reset), 8243BB88/8243EE28 (vbase dtors), 824583D8/82458498/82459C80, 82447778/82447890.
Cycle: tools/compile_one.py, work/reg.py ADDR=Name (no 0x), work/runbuild.py --all --update > work/build.log (tail -n 3).
Callees given bodies need __declspec(noinline) on the forward declaration or callers inline them.
Check: Live:: `scalar deleting destructor' rows show 0/0 in runbuild --fn (8243B7E8, 8241FFC0), unverified.
