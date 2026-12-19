// Z:\RTW\Depts\Prog\Libraries\Shared\NetworkCarWars/cCWSystemLink.h (part; only what retail 823C3620 shows)
#ifndef CCWSYSTEMLINK_H
#define CCWSYSTEMLINK_H

#include <new>

// PROVISIONAL name (from the source paths of 823C3620). Retail allocates a 1-byte instance (global 82D94DDC)
// and a 0x200-byte wide buffer (global 82D98EF8, terminator stored at +0x1FE).
class cCWSystemLink
{
public:
    static void Create(void* pArg); // retail 823C3620 PROVISIONAL name
    static cCWSystemLink* ms_pInstance; // retail 82D94DDC
    static char* ms_pBuffer;            // retail 82D98EF8
};

#endif // CCWSYSTEMLINK_H
