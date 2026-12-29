#include <xtl.h>
#include <xboxmath.h>
#include "fundamental/Vector.h"
// cInterceptAgent (evidenced by the RetName string "InterceptAgent"; agent base unmodelled)

// retail 8218FD70 (no .pdata): RetName virtual of cInterceptAgent (PROVISIONAL free-function form)
const char* cInterceptAgent_RetName_8218FD70(void* pThis)
{
    return "InterceptAgent";
}

extern void AI_cMoveAgentSub_Slot7_82192018(char* pThis);
extern float g_f8206F070;                                  // pi / 180
extern float g_f8207094C;

// retail 8218FD80 (vtable slot 7) - PROVISIONAL name: cInterceptAgent update: aims a fixed distance ahead of the target, then runs the move update.
void cInterceptAgent_Slot7_8218FD80(char* pThis)
{
    char* pList = *(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0x994;
    void** ppBegin = *(void***)(pList + 0x18);
    if (ppBegin)
    {
        void** ppEnd = *(void***)(pList + 0x1C);
        if (ppEnd - ppBegin)
        {
            void* pObj = ppEnd[-1];
            if (pObj)
            {
                typedef void (*tGetPos)(XMVECTOR*, void*);
                typedef float (*tGetHeading)(void*);
                typedef void (*tMoveTo)(void*, XMVECTOR*, int, int);
                XMVECTOR vPos;
                (*(tGetPos**)pObj)[0x24 / 4](&vPos, pObj);
                float fDegrees = (*(tGetHeading**)pObj)[0x48 / 4](pObj);
                Fun_Runtime::Vec3 vHeading = Fun_Runtime::HeadingFromAngle(fDegrees * g_f8206F070);
                float fAhead = g_f8207094C;
                XMVECTOR vAim = XMVectorAdd(vPos, XMVectorMultiply(XMVector3Normalize(*(XMVECTOR*)&vHeading), XMVectorReplicate(fAhead)));
                (*(tMoveTo**)pThis)[0x40 / 4](pThis, &vAim, 0, 0);
            }
        }
    }
    AI_cMoveAgentSub_Slot7_82192018(pThis);
}
