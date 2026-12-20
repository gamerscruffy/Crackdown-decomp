# HANDOFF (2026-12-20)
Status: Massive SDK pass done (MD5/MT/asset ctors+factories/AssetInfo/ClientCore/CZone/response parsers). Build green: 14403 match, LNK 0. functions.csv: 13132 matched, 3193 functional, 12134 todo.
Next family: Massive large parsers 82AA5FC0 (1664 B, IE block) and 82AA6640 (1004 B, asset block), called from 82AA6C80 (extern there); then 82AA0458/82AA0920.
Recipe: `tools/todo.py LO HI > work/todo_scan_X.txt` -> `fn.py 0xADDR` -> `dis.py 0xADDR N --calls` -> append raw-offset C (char* pThis) to src/middleware/massive/CRequest.cpp -> `compile_one.py` -> `work/reg.py ADDR=Name` -> one `runbuild.py --all --update > work/build_out.txt`.
Alt family: AI property loaders 82A0xxxx-82A4xxxx ("RawData"/"Class" strings; XML API 82A18768 GetChildByName, 82A18900 GetChild); needs owner classes first.
Blocked (docs/BLOCKED.md): 82A99D58/82A99F10/82A9A988 need a shared network header; 82AA3B88 HTTP header wrap. BLOCKED CMassiveAsset ctor line is stale (done).
ABI: float args take a GPR slot but pass in f1..; args past r10 go to stack. Check asm, not Ghidra hidden params.
Extern clash: sub_82A9B218 returns int (CRequest.cpp:300).
