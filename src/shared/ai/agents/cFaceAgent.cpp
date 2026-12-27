// cFaceAgent (evidenced by the RetName string "FaceAgent"; agent base unmodelled)

// retail 8218C9F0 (no .pdata): RetName virtual of cFaceAgent (PROVISIONAL free-function form)
const char* cFaceAgent_RetName_8218C9F0(void* pThis)
{
    return "FaceAgent";
}

extern void* Linear_8215FF50(void* pThis, int nOwner); // retail 8215FF50 (cAgent base constructor, stores owner at +0x58)
extern char Vtbl_8207D820[];
extern float g_f82BAB360;

// retail 8218DC38 - PROVISIONAL name: cFaceAgent constructor (vtable 8207D820, cAgent base; +0x68/+0x6C default floats, +0x70 = 1).
char* AI_cFaceAgent_Construct_8218DC38(char* pThis, int nOwner)
{
    Linear_8215FF50(pThis, nOwner);
    *(void**)pThis = Vtbl_8207D820;
    *(float*)(pThis + 0x68) = g_f82BAB360;
    pThis[0x70] = 1;
    *(float*)(pThis + 0x6C) = g_f82BAB360;
    return pThis;
}

// retail 8218DC98 (no .pdata) - PROVISIONAL name: cFaceAgent state-checksum virtual (same shape as 8218DF60: bumps the counter at +0x4A
// by 3 and accumulates the byte at +0x70 and the floats at +0x6C/+0x68 into the double at +0x38).
void cFaceAgent_Checksum_8218DC98(char* pThis)
{
    unsigned char b70 = (unsigned char)pThis[0x70];
    *(unsigned short*)(pThis + 0x4A) = *(unsigned short*)(pThis + 0x4A) + 3;
    *(double*)(pThis + 0x38) = (double)b70 + *(float*)(pThis + 0x6C) + *(float*)(pThis + 0x68) + *(double*)(pThis + 0x38);
}

// retail 8218DF60 (no .pdata) - PROVISIONAL name: cFaceAgent state-checksum virtual (slot 19 of vtable 8207D820, also used by
// cFaceAndPrimaryFireAgent). Bumps the counter at +0x4A by 6 and accumulates its state into the double at +0x38.
void cFaceAgent_Checksum_8218DF60(char* pThis)
{
    unsigned char b70 = (unsigned char)pThis[0x70];
    int i80 = *(int*)(pThis + 0x80);
    *(unsigned short*)(pThis + 0x4A) = *(unsigned short*)(pThis + 0x4A) + 6;
    *(double*)(pThis + 0x38) = (double)b70 + (double)i80 + *(float*)(pThis + 0x7C) + *(float*)(pThis + 0x78)
                               + *(float*)(pThis + 0x6C) + *(float*)(pThis + 0x68) + *(double*)(pThis + 0x38);
}

extern void sub_82195D18(void* pThis);              // retail 82195D18 (cNavigationAgent reset)
extern void sub_821FBD60(void* pThis, int nId);     // retail 821FBD60 (RemoveDynamicObject)
extern char* g_pUnknown82DE2368;

// retail 8218E5C0 (vtable 8207D820 slot 41) - PROVISIONAL name: releases the facing target: drops the reference count (+0xAA) of the
// target at +0x1A4, restores the owner's movement flags and removes the dynamic object (+0x160).
void cFaceAgent_Slot41_8218E5C0(char* pThis)
{
    sub_82195D18(pThis);
    char* pTarget = *(char**)(pThis + 0x1A4);
    pTarget[0xAA] += 0xFF;
    char* pEntity = *(char**)(pThis + 0x58);
    *(int*)(pThis + 0x1A4) = 0;
    char* pBrain = *(char**)(pEntity + 0xC0);
    char* pBody = *(char**)(pBrain + 0x124);
    pBody = pBody != 0 ? pBody - 0x20 : 0;
    char* pFlags = pBody + 0x1430;
    pFlags[0x4A0] = (pFlags[0x4A0] & 0xE7) | 8;
    pBrain[0xA80] = 0;
    unsigned short nObject = *(unsigned short*)(pThis + 0x160);
    if (nObject != 0)
    {
        sub_821FBD60(*(void**)(g_pUnknown82DE2368 + 0x160), nObject);
        *(unsigned short*)(pThis + 0x160) = 0;
    }
}
