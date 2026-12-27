# HANDOFF (S221)
Status: build_S221 = 18058 match / 7991 diff; functions.csv 16839 matched, 8534 functional, 15127 todo; no matched lost vs S217.
Done: Havok vehicle files; Kynapse vtable slots (XML loaders, CPathFinder in new PathFinder.cpp, Graph/EntityInfos/Avoidance/Agents/Managers).
Next family: remaining named-class Kynapse vtable slots, list in work/kyvt_left.txt (from work/kyvt.py); unnamed (s0..) tables have no owner, leave todo.
Recipe: dis.py each -> append to the class's src/middleware/kynapse file -> compile_one.py -> work/reg.py ADDR=Name -> runbuild.py --fn <Name> --diff.
Blocked: see docs/BLOCKED.md (S217 list: 822B02B0.. and unnamed vtables 8208A7C0/8208A754/8208A774).
