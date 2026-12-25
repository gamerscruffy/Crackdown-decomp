// hkListShape virtuals (Havok 4.x), raw-offset style. Layout: child entries at +0x10 (8 bytes each; pointer at +0),
// child count at +0x14. PROVISIONAL name from the "ListShape" class-name string used by slot 0 at 829572E0.
#include <xtl.h>
#include <xboxmath.h>

typedef void (*PFN_ChildAabb)(void* pChild, void* pXform, float fTol, __vector4* pOut);

// retail 829570E8: AABB of all children (child slot 3 = getAabb), merged by min/max into pOut[0]/pOut[1].
void hkListShape_GetAabb_829570E8(char* pThis, void* pXform, float fTol, __vector4* pOut)
{
    char* pEntries = *(char**)(pThis + 0x10);
    void* pFirst = *(void**)pEntries;
    ((PFN_ChildAabb)(*(void***)pFirst)[3])(pFirst, pXform, fTol, pOut);
    int nCount = *(int*)(pThis + 0x14);
    for (int i = 1; i < nCount; i++)
    {
        __vector4 vBox[2];
        void* pChild = *(void**)(pEntries + i * 8);
        ((PFN_ChildAabb)(*(void***)pChild)[3])(pChild, pXform, fTol, vBox);
        pOut[0] = XMVectorMin(pOut[0], vBox[0]);
        pOut[1] = XMVectorMax(pOut[1], vBox[1]);
    }
}

// retail 829571F8: stores nValue as the per-child info word (entry +4) of child nIndex in the child array at +0x10.
void sub_829571F8(void* pObj, int nIndex, int nValue)
{
    *(int*)(*(char**)((char*)pObj + 0x10) + nIndex * 8 + 4) = nValue;
}

void sub_8294EAC8(void* pArray, int nCapacity, int nElemSize); // hkArray reserve

// retail 82957210: fills the child array (hkArray at +0x10: data +0, size +4, capacity|flags +8) from pChildren[nCount],
// with an optional parallel array pInfos (stored at entry +4); adds a reference to each non-null child.
void hkListShape_SetChildren_82957210(char* pThis, void** pChildren, int nCount, int* pInfos)
{
    char* pArr = pThis + 0x10;
    int nCap = *(int*)(pArr + 8) & 0x3FFFFFFF;
    if (nCap < nCount)
    {
        int nNew = nCap * 2;
        if (nCount >= nNew)
            nNew = nCount;
        sub_8294EAC8(pArr, nNew, 8);
    }
    *(int*)(pArr + 4) = nCount;
    for (int i = 0; i < nCount; i++)
    {
        char* pChild = (char*)pChildren[i];
        if (pChild != 0)
        {
            *(char**)(*(char**)pArr + i * 8) = pChild;
            *(int*)(*(char**)pArr + i * 8 + 4) = pInfos ? pInfos[i] : 0;
            if (*(unsigned short*)(pChild + 4) != 0)
                *(short*)(pChild + 6) = (short)(*(short*)(pChild + 6) + 1);
        }
    }
}

class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool; // TLS slot 1 (offset 4)
extern char Vtbl_820E5958[]; // retail 820E5958
extern char Vtbl_82047704[]; // hkListShape vtable (PROVISIONAL)

// retail 82957448: destructor body. Releases every child, frees non-static child storage, resets vtable to the base.
void hkListShape_Dtor_82957448(char* pThis)
{
    *(char**)pThis = Vtbl_82047704;
    for (int i = 0; i < *(int*)(pThis + 0x14); i++)
    {
        char* pChild = *(char**)(*(char**)(pThis + 0x10) + i * 8);
        if (*(unsigned short*)(pChild + 4) != 0)
        {
            short nRef = (short)(*(short*)(pChild + 6) - 1);
            *(short*)(pChild + 6) = nRef;
            if (nRef == 0)
                ((void (*)(void*, int))(*(void***)pChild)[0])(pChild, 1);
        }
    }
    unsigned nCapacity = *(unsigned*)(pThis + 0x18);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0x10), nCapacity << 3, 0x14);
    *(char**)pThis = Vtbl_820E5958;
}

extern const char Glob_820476F8[]; // "ListShape"
extern const char Glob_820476EC[]; // "ChildPtrs"
extern const char Glob_820476E4[]; // per-child member name

// retail 829572E0: reports "ListShape", the child array ("ChildPtrs") when not static, each child, then slot 5.
void hkListShape_Accept_829572E0(char* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_820476F8, 1, pThis);
    unsigned nCapacity = *(unsigned*)(pThis + 0x18);
    if (!(nCapacity & 0x80000000))
    {
        ((void (*)(void*, const char*, int, void*, int, int))(*(void***)pVisitor)[1])(pVisitor, Glob_820476EC, 1,
            *(void**)(pThis + 0x10), *(int*)(pThis + 0x14) << 3, (int)(nCapacity << 3));
    }
    for (int i = 0; i < *(int*)(pThis + 0x14); i++)
    {
        ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[2])(pVisitor, Glob_820476E4, 1,
            *(void**)(*(char**)(pThis + 0x10) + i * 8));
    }
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

// retail 829573C8 (PROVISIONAL name): loaded-object constructor; does nothing for null, otherwise sets the reference count (+6) to 1 and installs the vtable.
void hkListShape_FinishLoad_829573C8(char* pThis)
{
    if (pThis == 0)
        return;
    *(short*)(pThis + 6) = 1;
    *(char**)pThis = Vtbl_82047704;
}

// retail 829571A8 (PROVISIONAL name): returns the child count at +0x14.
int hkListShape_RetChildCount_829571A8(char* pThis)
{
    return *(int*)(pThis + 0x14);
}

// retail 829571B0 (PROVISIONAL name): next shape key; -1 once the child count (+0x14) is reached.
int hkListShape_NextKey_829571B0(char* pThis, int nKey)
{
    int nNext = nKey + 1;
    if (nNext < *(int*)(pThis + 0x14))
        return nNext;
    return -1;
}
