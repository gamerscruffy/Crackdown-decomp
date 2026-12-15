# HANDOFF
Status: 12491 unique matched (13576 total match / 2451 diff), build green. Goal: continue decomp until user says stop; provisional names approved (documented `// PROVISIONAL`).
Done this session: animation families (src/shared/animation/cAnimActions.*), prop script methods (props/Constrained/PropStateSlots.h views + cHinged/cPrismatic/cSpinningProp methods).
Lever: `python -I work/luareg.py` -> work/luareg.txt lists todo funcs with OFFICIAL script names (registrar func, addr, size, name). Done: Rot*/Slide*/Spin*. Sound four blocked (BLOCKED.md). Next: SetStreetEnabled 821C4058, Show 823DD870, fullcity 8260D188, gamertag 826624B0, EvaluatePosition 82169D28, RetDoBossAndFinaleCrimeChecks 821F91B8.
Recipe: `tools/dis.py 0xADDR N`, write method, `python work/reg.py ADDR=Class::Name`, `python -I work/runbuild.py --all --update > work/build_all.txt 2>&1; tail -3 work/build_all.txt`.
Still functional (DIFF): 822331A0, 82233288, 82233358 (+4 B), 82243898 (jump table), cPrismaticProp ctor 825251D0.
ASK USER: objdiff_map line `_XuiMessageExtra 826E5C68` (denied for me; needs your approval), BLOCKED.md "wcscmp" line, 13 XAudio rows via work/libplace.py, keep Std*/cVectorInstances files, comparator fix for ~15 CRT SEH-prefix diffs.
On stop: trail check, update README progress, commit explicit paths (incl. src/shared/animation/cAnimActions.*, PropStateSlots.h), never -A, never push.
