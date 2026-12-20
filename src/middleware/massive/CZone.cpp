// Massive ad client SDK (third-party); PROVISIONAL raw-offset model.
extern void* sub_82A9FC50(void* pThis, const char* pName);
extern int sub_82A9B028(void* pThis, const char* pName); // IsValidHandle
extern int sub_82AC3D40(const char* pStr);                // strlen
extern void sub_82AB6918(void* pDst, const void* pSrc, int nLen); // memcpy
extern void* (*g_f82BA37F4)(int);
extern void* sub_82A9B068(void* pThis, int nCode, const char* pMsg, ...);
extern void sub_8294EF18(int nLevel, int nTag, const char* pFmt, ...);
extern const char Glob_8207CAA8[];
extern const char Glob_82060954[]; // CZone name string
extern const char Glob_82060918[]; // "*ADDED ZONE: %s"
extern const char Glob_82060928[]; // "ALLOCATION Failed for m_pName"
extern void* Vtbl_82060948;

// retail 82A9DDC8 - CZone::CZone(const char* pName)
void* AI_CZone_Construct_82A9DDC8(int* pThis, const char* pName)
{
    sub_82A9FC50(pThis, Glob_82060954);
    *(void***)pThis = &Vtbl_82060948;
    for (int i = 10; i <= 0x17; i++)
        pThis[i] = 0;
    int nCode;
    if (sub_82A9B028(pThis, pName) == 0)
    {
        nCode = -300;
    }
    else
    {
        int nLen = sub_82AC3D40(pName) + 1;
        pThis[0xE] = (int)g_f82BA37F4(nLen);
        if (pThis[0xE] != 0)
        {
            sub_82AB6918((void*)pThis[0xE], pName, nLen);
            sub_8294EF18(5, pThis[3], Glob_82060918, pName);
            return pThis;
        }
        sub_8294EF18(2, pThis[3], Glob_82060928);
        nCode = -99;
    }
    sub_82A9B068(pThis, nCode, Glob_8207CAA8);
    pThis[4] = 0;
    return pThis;
}

extern int sub_82ABA9D8(int nChar);                                  // tolower
extern int sub_82AB9440(const void* pA, const void* pB, int nLen);   // memcmp

// retail 82A9ECD0 - PROVISIONAL name: case-insensitive name compare; -1 on null, -2 on length mismatch, else memcmp result
int AI_Massive_CompareNoCase_82A9ECD0(const char* pA, const char* pB)
{
    if (pA == 0 || pB == 0)
        return -1;
    unsigned short nLen = (unsigned short)sub_82AC3D40(pA);
    if (nLen != sub_82AC3D40(pB))
        return -2;
    char bufB[0x80];
    char bufA[0x80];
    if (nLen != 0)
    {
        unsigned short i = 0;
        do
        {
            bufA[i] = (char)sub_82ABA9D8(pA[i]);
            bufB[i] = (char)sub_82ABA9D8(pB[i]);
            i++;
        } while (i < nLen);
    }
    return sub_82AB9440(bufA, bufB, nLen);
}

extern int g_f82D2B1E4; // PROVISIONAL
extern char* sub_82A99228(); // client core getter
extern void* sub_82AA5D20(void* pMem);  // CRequestEnterZone ctor
extern void* sub_82AA6F60(void* pMem);  // CRequestExitZone ctor
extern void* sub_82A9EF90(unsigned nSize); // SDK operator new
extern long long sub_82AA6BF8(void* pReq, void* pZone, int nName, int nA, int nB, unsigned nPort);  // CRequestZone::Create
extern int sub_82AA7378(void* pReq, void* pZone, int nName, int nA, int nB, unsigned nPort);        // CRequestZone::CreateB
extern long long sub_82A9C180(void* pReq); // CRequest::Submit
extern void sub_82A9DED8(void* pZone);
extern void sub_82A9B290(void* pList);
extern int sub_82A9B2C8(void* pList);
extern void sub_82A9B2A0(void* pList);
extern const char Glob_82060998[]; // "Failed to Submit Request for Enter Zone: %d"
extern const char Glob_820609C4[]; // "Failed to Create Request for Enter Zone: %d"
extern const char Glob_820609F0[]; // "ALLOCATION Failed for CRequestEnterZone"
extern const char Glob_82060A68[]; // "ALLOCATION Failed for CRequestExitZone"
extern const char Glob_82060A18[]; // "Failed to Submit Request to Exit Zone"
extern const char Glob_82060A40[]; // "Failed to Create Request to Exit Zone"

// retail 82A9E460 - PROVISIONAL name: CZone::Update - drive the zone state machine (1 = enter, 2 = release subscribers, 0x11 = exit)
int AI_CZone_Update_82A9E460(char* pThis)
{
    if (g_f82D2B1E4 == 0)
        return 0;
    int nState = *(int*)(pThis + 0x10);
    if (nState == 0)
        return 0;
    *(int*)(pThis + 4) = 0;
    int nCode;
    const char* pMsg;
    if (nState == 1)
    {
        void* pMem = sub_82A9EF90(0x78);
        void* pReq = pMem ? sub_82AA5D20(pMem) : 0;
        if (pReq == 0)
        {
            sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_820609F0);
            nCode = -99;
            pMsg = Glob_8207CAA8;
        }
        else
        {
            char* pCore = sub_82A99228();
            if (pCore == 0)
            {
                sub_82A9B068(pThis, -200, Glob_8207CAA8);
                return 0;
            }
            long long nRes = sub_82AA6BF8(pReq, pThis, *(int*)(pThis + 0x38), *(int*)(pCore + 0x3C), *(int*)(pCore + 0x40), *(unsigned*)(pCore + 0x44) & 0xFFFF);
            if (nRes == 0)
            {
                nRes = sub_82A9C180(pReq);
                if (nRes == 0)
                {
                    *(int*)(pThis + 0x10) = 0xF;
                    *(int*)(pCore + 0x10) = 0xF;
                    return 1;
                }
                sub_82A9B068(pThis, (int)nRes, Glob_82060998);
            }
            else
            {
                // ORIGINAL BUG: format string has a %d but no argument is passed
                sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_820609C4);
            }
            *(int*)(pThis + 0x10) = 0;
            return 0;
        }
    }
    else
    {
        if (nState == 2)
        {
            char* pList = pThis + 0x3C;
            sub_82A9B290(pList);
            while (*(int*)(pThis + 0x44) != 0)
            {
                int* pItem = (int*)sub_82A9B2C8(pList);
                (*(void (**)(int*))(*(int*)pItem + 0xC))(pItem);
                sub_82A9B2A0(pList);
            }
            return 1;
        }
        if (nState != 0x11)
            return 1;
        void* pMem = sub_82A9EF90(0x50);
        void* pReq = pMem ? sub_82AA6F60(pMem) : 0;
        if (pReq == 0)
        {
            sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82060A68);
            nCode = -99;
            pMsg = Glob_8207CAA8;
        }
        else
        {
            char* pCore = sub_82A99228();
            if (sub_82AA7378(pReq, pThis, *(int*)(pThis + 0x38), *(int*)(pCore + 0x3C), *(int*)(pCore + 0x40), *(unsigned*)(pCore + 0x44) & 0xFFFF) == 0)
            {
                sub_82A9DED8(pThis);
                if (sub_82A9C180(pReq) == 0)
                {
                    *(int*)(pThis + 0x10) = 0x10;
                    return 1;
                }
                nCode = -297;
                pMsg = Glob_82060A18;
            }
            else
            {
                nCode = -297;
                pMsg = Glob_82060A40;
            }
        }
    }
    sub_82A9B068(pThis, nCode, pMsg);
    *(int*)(pThis + 0x10) = 0;
    return 0;
}
