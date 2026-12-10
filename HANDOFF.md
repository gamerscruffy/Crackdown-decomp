# HANDOFF
Status: 5760 tracked matched / 5751 built MATCH. S148: XDK library matcher named ~4,640 rows (tools/libmatch.py -> libprop.py -> libapply.py --write; names only, status stays todo). XUI Create/Destroy/_ObjectProc added in src/xui/.
Next: XUI diffs in XuiClassRegister.cpp: Text/TextPresenter/ImagePresenter/Image/Scene need real ctors; DestroyInstance - XuiDelete may not be inlining (check with PEDIFF_OURS=1); Figure/Edit/Transition retail calls a deleting dtor.
Names still to mine: 142 relocation conflicts; ~100 placeholder rows in legacy core/*Wrappers files now have real names - migrate to owner files.
Then: _Tree::erase / vector push_back families; XUIFE_U_cSingleton Instance family needs real class names.
XUIFE_SingletonShapes.cpp (broke the build) is in work/*.bak. Shape twins only with real names.
Recipe: hold early-loaded float in a local, make tail stores `volatile` in retail order.
Run builds via `python -I work/runbuild.py`. Don't use src/xdk (gitignored).
Open: AI::Spawn family needs Vec3 by-value ABI.
