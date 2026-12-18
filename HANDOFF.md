# Handoff
Status: build green (14339 match / 2685 diff; 13019 marked matched by build). functions.csv: 13067 matched, 2694 functional, 12698 todo. Net family cNetPlayerSession.cpp 82470F18..82473F58 done.
Family: net records (raw `char*` offsets, declared-only `sub_ADDR` externs, PROVISIONAL names, send via sub_82465478 then `*(int*)(pThis+4)+=size`).
Recipe: `tools/todo.py 0x82470000 0x82472228` -> `fn.py --no-code` -> `fn.py`/`tools/dis.py 0xADDR N` -> `compile_one.py` -> `work/reg.py ADDR=Name` -> one `work/runbuild.py --all --update` (background).
Next todos: 82470180 82470370 82470950 82470A70 82470BA8 82470C20 82470E50 82471D80 82471F28 (764B), 82472D48 (960B); owners elsewhere: 824711C8 (cCWNetServerManager), 82471518 (cNetCharacter).
Blocked (docs/BLOCKED.md): 82473410 (VMX slerp), 82478C48, 824769E8; 82475A28 owner unknown.
Known inexact: cNetSatchelCharge_ReallocRecordBuffer_824792B8 calls sub_82475E40 with old 1-arg extern.
