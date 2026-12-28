// cTraversalCallback (owner: the "cTraversalCallback.cpp" allocation hint in retail 82166368; path from the
// prototype builds' source paths).

#include <math.h>
#include <new>
#include "fundamental/Memory.h"

extern "C" void* sub_82167F08(void* pThis, unsigned nArg0, unsigned nArg1); // constructor of the 0x100-byte event
extern "C" void sub_82A27C50(void* pThis, float fLength);

namespace Fun_Runtime
{
// retail 82166368 - PROVISIONAL name: cTraversalCallback: takes its request, raises the event for it and starts
// the traversal over the distance between the request's two points.
void cTraversalCallback_Start_82166368(char* pThis, char* pRequest)
{
    typedef void (*Fn)(char*);
    ((Fn)(*(void***)pThis)[5])(pThis);
    *(char**)(pThis + 0x48) = pRequest;

    void* pMemory = AllocateNormalForced(0x100, 0x10, (eMemType)0x26);
    void* pEvent = 0;
    if (pMemory != 0)
    {
        char* pCurrent = *(char**)(pThis + 0x48);
        char* pSource = *(char**)(pCurrent + 0x28);
        if (pSource != 0 && pSource != (char*)0x20)
            ;
        else
            pSource = 0;
        pEvent = sub_82167F08(pMemory, *(unsigned*)(pCurrent + 0x428), (unsigned)pSource);
    }
    *(void**)(pThis + 0x4C) = pEvent;

    char* pCurrent = *(char**)(pThis + 0x48);
    const float* pFrom = (const float*)(pCurrent + 0x3E0);
    const float* pTo = (const float*)(pCurrent + 0x3F0);
    float x = pFrom[0] - pTo[0];
    float y = pFrom[1] - pTo[1];
    float z = pFrom[2] - pTo[2];
    sub_82A27C50(pThis, sqrtf(x * x + y * y + z * z) + *(float*)(pCurrent + 0x414));
    *(int*)(pThis + 0x38) = 1;
}
}
