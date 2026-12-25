// XUIFE_S_ROH_cScroller.cpp - Roll of Honour scroller physics

extern int sub_827438A0(long long* pCounter); // retail 827438A0: stores timebase, returns 1
extern char* g_pUnknown835AA884;
extern float g_f82DE2670;
extern float g_f82BA8F38;
extern int sub_8269B320(int pObj, float* pOut1, float* pOut2); // retail 8269B320: XuiSendMessage wrapper, HRESULT
extern "C" float sub_8264ECE0(char* pThis, float fPos);
extern "C" void sub_8264F298(void* pObj, int a, int b, int c, int d);
extern float g_f82CFE05C;   // retail 82CFE05C
int sub_826E1AC0(int pObj, float* pOut);         // retail 826E1AC0 (object extent: writes width/height at +0/+4)
extern "C" void sub_82692F50(int pObj, int nX, int nY);     // retail 82692F50 (set position)

namespace XUIFE { namespace S { namespace ROH {

float cScroller_GetOverscroll_8264EE98(char* pThis);
float cScroller_GetViewOffset_8264EEF0(char* pThis);
float cScroller_GetViewEnd_8264EF88(char* pThis);
float cScroller_GetViewCentre_8264EFF0(char* pThis);

// 0x8264E798 PROVISIONAL name; lays out each entry (+0x14 vector of 8-byte items, item+4 = entry object) along the scroll
// range: shows/positions entries inside the visible window with a fade factor near its ends, hides the rest
void cScroller_LayoutEntries_8264E798(char* pThis)
{
    float fPos = cScroller_GetOverscroll_8264EE98(pThis);
    char* pVec = *(char**)(pThis + 0x14);
    char* pIt = *(char**)(pVec + 0xC);
    if (pIt == *(char**)(pVec + 0x10))
        return;
    float fScale = g_f82BA8F38;
    do
    {
        void** pObj = *(void***)(pIt + 4);
        float fStart = sub_8264ECE0(pThis, fPos);
        float fEnd = (float)((unsigned (*)(void*))((void**)*pObj)[3])(pObj) + fStart;
        void** pExt = *(void***)(pThis + 0x1C);
        if (fStart >= (float)((unsigned (*)(void*))((void**)*pExt)[5])(pExt)
            && (pExt = *(void***)(pThis + 0x1C),
                fEnd <= cScroller_GetViewOffset_8264EEF0(pThis) + (float)((unsigned (*)(void*))((void**)*pExt)[5])(pExt)))
        {
            if (*((unsigned char*)pObj + 0x10) == 0)
                ((void (*)(void*, void*))((void**)*pObj)[4])(pObj, *(void**)(pThis + 0xC));
            float fA, fB;
            sub_8269B320(*(int*)(*(char**)(pThis + 0xC) + 4), &fA, &fB);
            sub_8264F298(pObj, 0, (int)fA, (int)fStart, (int)fEnd);
            if (fStart < cScroller_GetViewCentre_8264EFF0(pThis))
            {
                void** pFade = *(void***)(pIt + 4);
                float fRange = cScroller_GetViewOffset_8264EEF0(pThis) * fScale;
                void** pExt2 = *(void***)(pThis + 0x1C);
                float fLo = (float)((unsigned (*)(void*))((void**)*pExt2)[5])(pExt2);
                ((void (*)(void*, float))((void**)*pFade)[2])(pFade, (fStart - fLo) / fRange);
            }
            else
            {
                float fRange = cScroller_GetViewOffset_8264EEF0(pThis) * fScale;
                if (fEnd > cScroller_GetViewEnd_8264EF88(pThis) - fRange)
                {
                    void** pFade = *(void***)(pIt + 4);
                    float fRange2 = cScroller_GetViewOffset_8264EEF0(pThis) * fScale;
                    ((void (*)(void*, float))((void**)*pFade)[2])(pFade, (cScroller_GetViewEnd_8264EF88(pThis) - fEnd) / fRange2);
                }
                else
                    ((void (*)(void*, float))((void**)*(void***)(pIt + 4))[2])(*(void**)(pIt + 4), g_f82CFE05C);
            }
        }
        else if (*((unsigned char*)pObj + 0x10) != 0)
            ((void (*)(void*))((void**)*pObj)[5])(pObj);
        void** pEnt = *(void***)(pIt + 4);
        fPos += (float)((unsigned (*)(void*))((void**)*pEnt)[3])(pEnt);
        pIt += 8;
    } while (pIt != *(char**)(*(char**)(pThis + 0x14) + 0x10));
}

// 0x8264EA78
void cScroller_Update_8264EA78(char* pThis)
{
    long long counter;
    if (*(float*)(pThis + 0x30) < 0.0f) {
        sub_827438A0(&counter);
        *(float*)(pThis + 0x30) = (float)counter * g_f82DE2670;
        return;
    }
    sub_827438A0(&counter);
    float now = (float)counter * g_f82DE2670;
    float dt = now - *(float*)(pThis + 0x30);
    if (dt < 0.0001f)
        return;
    unsigned state = *(unsigned*)(pThis + 0x20);
    if (state < 1) {
        if (now >= *(float*)(pThis + 0x34))
            *(unsigned*)(pThis + 0x20) = 2;
    } else if (state == 1) {
        float vel = *(float*)(pThis + 0x2C) * dt + *(float*)(pThis + 0x28);
        *(float*)(pThis + 0x30) = now;
        *(float*)(pThis + 0x28) = vel;
        *(float*)(pThis + 0x24) = vel * dt + *(float*)(pThis + 0x24);
        return;
    } else if (state < 3) {
        float speed = *(float*)(g_pUnknown835AA884 + 0x108);
        float vel = (*(float*)(pThis + 0x28) < 0.0f) ? -speed : speed;
        *(float*)(pThis + 0x28) = vel;
        *(float*)(pThis + 0x30) = now;
        *(float*)(pThis + 0x24) = vel * dt + *(float*)(pThis + 0x24);
        return;
    }
    *(float*)(pThis + 0x30) = now;
}

// Owner evidence: same class as cScroller_Update_8264EA78 (state at +0x20, position +0x24, velocity +0x28/+0x2C, global 835AA884).
static unsigned cScroller_GetExtent(char* pThis)
{
    void* pObj = *(void**)(pThis + 0x1C);
    return ((unsigned (*)(void*))(*(void***)pObj)[5])(pObj);
}

// 0x8264EBC8
int cScroller_StartReverse_8264EBC8(char* pThis)
{
    if (g_pUnknown835AA884 != 0 && *(int*)(pThis + 0x20) != 1) {
        *(float*)(pThis + 0x28) = -*(float*)(g_pUnknown835AA884 + 0x10C);
        *(float*)(pThis + 0x2C) = -*(float*)(g_pUnknown835AA884 + 0x110);
        *(int*)(pThis + 0x20) = 1;
    }
    return 1;
}

// 0x8264EC10
int cScroller_StartForward_8264EC10(char* pThis)
{
    if (g_pUnknown835AA884 != 0 && *(int*)(pThis + 0x20) != 1) {
        *(float*)(pThis + 0x28) = *(float*)(g_pUnknown835AA884 + 0x10C);
        *(float*)(pThis + 0x2C) = *(float*)(g_pUnknown835AA884 + 0x110);
        *(int*)(pThis + 0x20) = 1;
    }
    return 1;
}

// 0x8264EC50
int cScroller_Stop_8264EC50(char* pThis)
{
    if (g_pUnknown835AA884 != 0 && *(int*)(pThis + 0x20) == 1) {
        long long counter;
        sub_827438A0(&counter);
        *(int*)(pThis + 0x20) = 0;
        *(float*)(pThis + 0x34) = (float)counter * g_f82DE2670 + *(float*)(g_pUnknown835AA884 + 0x104);
    }
    return 1;
}

float cScroller_GetContentLength_8264EDC0(char* pThis);

// 0x8264ECE0 PROVISIONAL name: wraps fPos into the scroll range [extent, extent + content length] by repeatedly adding/subtracting the span
float cScroller_WrapPosition_8264ECE0(char* pThis, float fPos)
{
    float fMin = (float)cScroller_GetExtent(pThis);
    float fExtent = (float)cScroller_GetExtent(pThis);
    float fMax = cScroller_GetContentLength_8264EDC0(pThis) + fExtent;
    if (fPos < fMin)
    {
        do
            fPos = (fMax - fMin) + fPos;
        while (fPos < fMin);
    }
    if (fPos > fMax)
    {
        do
            fPos = fPos - (fMax - fMin);
        while (fPos > fMax);
    }
    return fPos;
}

// 0x8264EDC0 PROVISIONAL name: lazily sums the lengths (vtable slot 3) of all entries (+0x14 vector of 8-byte items) into +0x210 and caches it (flag +0x214)
float cScroller_GetContentLength_8264EDC0(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x214) == 0)
    {
        *(float*)(pThis + 0x210) = 0.0f;
        char* pIt = *(char**)(*(char**)(pThis + 0x14) + 0xC);
        while (pIt != *(char**)(*(char**)(pThis + 0x14) + 0x10))
        {
            void** pObj = *(void***)(pIt + 4);
            float fLen = (float)((unsigned (*)(void*))((void**)*pObj)[3])(pObj);
            pIt += 8;
            *(float*)(pThis + 0x210) = fLen + *(float*)(pThis + 0x210);
        }
        *(unsigned char*)(pThis + 0x214) = 1;
    }
    return *(float*)(pThis + 0x210);
}

// 0x8264F298 PROVISIONAL name: centres the entry's element inside the box (nBoxX, nBoxY, nBoxEnd): X = (nBoxX - width) / 2, then Y = (nBoxEnd - height - nBoxY) / 2 + nBoxY
void cScroller_CentreEntryElement_8264F298(char* pThis, int nUnused, int nBoxX, int nBoxY, int nBoxEnd)
{
    float fA, fB;
    float fExt[2];
    int nElem = *(int*)(*(int*)(*(int*)(pThis + 0xC) + 8) + 4);
    sub_8269B320(nElem, &fA, &fB);
    nElem = *(int*)(*(int*)(*(int*)(pThis + 0xC) + 8) + 4);
    sub_826E1AC0(nElem, fExt);
    sub_82692F50(nElem, (nBoxX - (int)fA) / 2, (int)fExt[1]);
    nElem = *(int*)(*(int*)(*(int*)(pThis + 0xC) + 8) + 4);
    sub_8269B320(nElem, &fB, &fA);
    nElem = *(int*)(*(int*)(*(int*)(pThis + 0xC) + 8) + 4);
    sub_826E1AC0(nElem, fExt);
    sub_82692F50(nElem, (int)fExt[0], ((nBoxEnd - (int)fA) - nBoxY) / 2 + nBoxY);
}

// 0x8264EE98
float cScroller_GetOverscroll_8264EE98(char* pThis)
{
    return (float)cScroller_GetExtent(pThis) - *(float*)(pThis + 0x24);
}

// 0x8264EEF0
float cScroller_GetViewOffset_8264EEF0(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x1C);
    float fY, fX;
    sub_8269B320(*(int*)(*(int*)(pThis + 0xC) + 4), &fY, &fX);
    return (float)(int)fX - (float)((unsigned (*)(void*))(*(void***)pOwner)[5])(pOwner);
}

// 0x8264EF88
float cScroller_GetViewEnd_8264EF88(char* pThis)
{
    float fExtent = (float)cScroller_GetExtent(pThis);
    return cScroller_GetViewOffset_8264EEF0(pThis) + fExtent;
}

// 0x8264EFF0
float cScroller_GetViewCentre_8264EFF0(char* pThis)
{
    float fExtent = (float)cScroller_GetExtent(pThis);
    return cScroller_GetViewOffset_8264EEF0(pThis) * g_f82BA8F38 + fExtent;
}

}}}
