# Handoff (2026-12-01, session 50)
- STATUS: 4998 matched, ~1500 functional (Linear/Wrapper families), ~21.2k todo. Committed locally; user pushes.
- New this session: ContainerClear/VectorTidy/StaticContainerDtor, ShaderDeclEmit, RegistryEntryInit, DerivedCtor, ArgBlockCall, PooledCreate (functional, cr0 vs cr6), ErrorSetter2, GenericWrappers, and LinearFuncs*.cpp (branch-free decompiler output; 595 matched, 472 functional).
- KEY TOOL: tools/scratch_gen/ (lin.py symbolic straight-line decompiler -> C; gen10.py driver `python tools/scratch_gen/gen10.py 60 OutFile.cpp mk.json` with PYTHONPATH=tools/scratch_gen, then `python -I work/ren.py work/mk.json Linear`, then `build.py --update`; unren.py reverts rows to todo for regeneration). Run gen10 with larger max_n (e.g. 100) for more.
- IN THE MIDDLE OF: extending lin.py coverage. Added absolute globals (g_i_ADDR externs). Next: floats (lfs/stfs, f1 params), 'undefined' reg uses, mtctr/bctrl virtual calls beyond ctr from load, simple if (cmplwi+beq) blocks; remaining functional diffs are mostly store-order/scheduling.
- Frame sizing for stack locals: size = max(need,4) if frame-0x50<=0x10 else frame-0x50-16 (empirical).
- Left/ruled out: vector<T*> statics 82139D80/8213A868, EH funclets 829FF004/82AB710C, MakeNew factories, 82A0F9D8.
