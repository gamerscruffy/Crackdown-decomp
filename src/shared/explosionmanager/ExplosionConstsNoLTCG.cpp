// PROVISIONAL: explosionmanager's copy of the shared header constant block (retail 82C3E364: int 0, 1, 2,
// 100, then float 0, 1, 2, 100). Compiled without /GL (tools/tuflags.txt) so LTCG cannot see that its
// address is never taken: retail reloads it after every store through `this` (cExplosionEffect ctor), which
// only happens while a store may alias it. Replace with the real header once it is identified.
#include "ExplosionConsts.h"

sConstBlock_Provisional g_Consts = { 0, 1, 2, 100, 0.0f, 1.0f, 2.0f, 100.0f };
