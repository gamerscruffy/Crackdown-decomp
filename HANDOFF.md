# HANDOFF
Status: 5747 tracked matched / 5738 built MATCH. S147: 18 Kynapse Register + 25 Xui::CXuiClassBase<T>::Register (src/xui/, /Os).
Next: those 25 XUI classes' CreateInstance/DestroyInstance/_ObjectProc (~50 small funcs). Draft: work/s147_methods.py (dumps bodies) then work/s147_genxui2.py; give every element class the CXuiElementAlloc base first (draft failed to compile on that).
Then: _Tree::erase / vector push_back families (twins functional only, inlining differs); XUIFE_U_cSingleton Instance family needs real class names.
XUIFE_SingletonShapes.cpp (broke the build) moved to work/*.bak. Shape twins only with real names (see learnings).
Recipe: hold early-loaded float in a local, make tail stores `volatile` in retail order. Near-misses: cSpinningProp 9, cTransformingTruck 2w, cAIAnimEventProfile 7, cAmbientVFX 16.
Run builds via `python -I work/runbuild.py`. Don't use src/xdk (gitignored).
Open: AI::Spawn family needs Vec3 by-value ABI.
