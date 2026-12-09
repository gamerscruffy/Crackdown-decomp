# HANDOFF
Status: 5704 tracked matched / 5695 built MATCH (work/s146f.log). S146: 48 Kynapse registrar functions (src/middleware/kynapse/ClassRegistrar.*, /Os).
Next: its 18 Register functions (204 vs 200 B); XUI register family 826DA3B0/826DA308 (likely XuiRegisterClass); _Tree::erase, vector push_back families.
Shape-twin clones match easily but are only wanted with real names in owner files (no grab-bags; see learnings). XUIFE_U_cSingleton Instance family (12, retail line 51) needs real class names.
Leftover: src/shared/xuifrontend/utility/XUIFE_SingletonShapes.cpp fails to compile (header removed); delete it before building.
Recipe: hold early-loaded float in a local, make tail stores `volatile` in retail order. Near-misses: cSpinningProp 9, cTransformingTruck 2w, cAIAnimEventProfile 7, cAmbientVFX 16.
Run builds via `python -I work/runbuild.py` (not tools/build.py).
Open: AI::Spawn family needs Vec3 by-value ABI (retail passes in GPRs).
