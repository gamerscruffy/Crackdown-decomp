// hkTriangleShape virtuals (Havok 4.x), raw-offset style. PROVISIONAL name: slot 0 of the shape table whose
// class-name string at 82047740 is "TriangleShp" (same visitor pattern as hkBoxShape slot 0).

extern const char Glob_82047740[]; // "TriangleShp"

typedef void (*PFN_TriVisit)(void* pThis, const char* pName, int nFlag, void* pOwner);
typedef void (*PFN_TriVoid)(void* pThis);

// retail 829575F0: reports the class name to the visitor, then calls slot 5 (+0x14) on it.
void hkTriangleShape_Accept_829575F0(void* pThis, char* pVisitor)
{
    void** pVtbl = *(void***)pVisitor;
    ((PFN_TriVisit)pVtbl[0])(pVisitor, Glob_82047740, 1, pThis);
    pVtbl = *(void***)pVisitor;
    ((PFN_TriVoid)pVtbl[5])(pVisitor);
}

struct hkTriangleShapeInfoOut
{
    int m_nType;   // +0
    char m_bFlag;  // +4
};

extern char Vtbl_82097890[]; // hkTriangleShape vtable (PROVISIONAL; slot 1 = hkTriangleShape_Accept_829575F0)

// retail 829575D0 (PROVISIONAL name): returns the shape type id 6.
int hkTriangleShape_RetShapeType_829575D0(char* pThis)
{
    return 6;
}

// retail 829575D8 (PROVISIONAL name): reports shape type 3 with the flag byte set.
void hkTriangleShape_GetShapeInfo_829575D8(char* pThis, hkTriangleShapeInfoOut* pOut)
{
    pOut->m_nType = 3;
    pOut->m_bFlag = 1;
}

// retail 82957650 (PROVISIONAL name): loaded-object constructor; does nothing for null, otherwise sets the reference count (+6) to 1 and installs the vtable.
void hkTriangleShape_FinishLoad_82957650(char* pThis)
{
    if (pThis == 0)
        return;
    *(short*)(pThis + 6) = 1;
    *(char**)pThis = Vtbl_82097890;
}

// retail 82957670 (PROVISIONAL name): for each of nCount 16-bit offsets, copies the vec4 at pThis + 0x10 + offset
// into pOut and replaces its w with the bit pattern (offset | 0x3F000000).
void hkTriangleShape_Slot10_82957670(char* pThis, unsigned short* pOffsets, int nCount, unsigned int* pOut)
{
    for (int i = 0; i < nCount; i++)
    {
        unsigned int nOff = pOffsets[i];
        const unsigned int* pSrc = (const unsigned int*)(pThis + 0x10 + nOff);
        pOut[0] = pSrc[0];
        pOut[1] = pSrc[1];
        pOut[2] = pSrc[2];
        pOut[3] = nOff | 0x3F000000;
        pOut += 4;
    }
}
