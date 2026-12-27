# HANDOFF (S217)
Status: build_S217 = 18024 match / 7784 diff; functions.csv 16805 matched, 8327 functional, 15368 todo.
Done: cCharacterController 822A6xxx-822B3C30 (+sub_822B28D0); cCharacterMotion (vtable 8208ABE0) owns 822B7A50 + 822BB180-822BBAA0. VMX written as scalar C (dot3/normalize/memcpy16) so those stay `functional`, not MATCH.
Blocked (see docs/BLOCKED.md): 822B02B0, 822B3D58, 822B7E70, 822A8FA0, 822A9E78, 822AD4F0, 822AFC20, 822B0C28, 822B3840; ownerless 822B5700-822B76A8; unnamed classes vtable 8208A7C0/8208A754/8208A774 (822BBC30-822BE060); 822D0xxx-822D5xxx helpers.
Next: find owner names for those vtables (strings/callers), then write them; then VMX diff fixes via `runbuild.py --fn <Name> --diff`.
Recipe: tools/todo.py LO HI -> fn.py -> compile_one.py <file> -> work/reg.py ADDR=Name -> runbuild.py --all --update > work/build_X.txt.
