#ifndef CGANGENFORCERMANAGER_H
#define CGANGENFORCERMANAGER_H

#include "fundamental/cQList.h"

// PROVISIONAL names: payload types of the two 10-entry lists at +0x10 / +0x24 of the gang enforcer manager.
// Sizes from the retail pool allocations (0x140 and 0xD0 bytes).
struct sGangEnforcerEntry { char m_Unknown0[0x10]; };
struct sGangEnforcerRef { char m_Unknown0[4]; };

QLIST_WITH_POOL_DECLARE(sGangEnforcerEntry, 10)
QLIST_WITH_POOL_DECLARE(sGangEnforcerRef, 10)

#endif
