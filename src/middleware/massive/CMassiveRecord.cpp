// Massive ad client SDK (third-party); PROVISIONAL raw-offset model. Base ctor 82A9B0C0(this, name).
extern void* sub_82A9B0C0(void* pThis, const char* pName);
extern const char Glob_820624D0[]; // "CMassiveRecord"
extern void* Vtbl_820624CC;

// retail 82AA78F8 - CMassiveRecord::CMassiveRecord(int nId)
int* AI_CMassiveRecord_Construct_82AA78F8(int* pThis, int nId)
{
    sub_82A9B0C0(pThis, Glob_820624D0);
    pThis[5] = nId;
    pThis[10] = 0;
    *(void***)pThis = &Vtbl_820624CC;
    pThis[8] = 0;
    pThis[0xE] = 0;
    pThis[0xD] = 0;
    pThis[0xC] = 0;
    pThis[6] = 0;
    *(__int64*)(pThis + 0x14) = 0;
    *(__int64*)(pThis + 0x12) = 0;
    *(__int64*)(pThis + 0x10) = 0;
    *(short*)(pThis + 0xB) = 0;
    *(short*)(pThis + 0x16) = 0;
    *(short*)(pThis + 9) = 0;
    *(short*)(pThis + 7) = 0;
    return pThis;
}
