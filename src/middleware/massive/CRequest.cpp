// Massive ad client SDK (third-party); PROVISIONAL raw-offset model (CRequest named by the call-graph symbol CRequest::Allocate).
extern void sub_82A9FD38(void* pOwner, void* pRequest);
extern int sub_82A9BCE8(void* pRequest, void* pArg);
extern long long sub_82A9B068(void* pRequest, int nCode, const char* pMsg, ...);
extern const char Glob_820602E4[]; // "Could not allocate raw data buffer."

// retail 82A9C5E8 - PROVISIONAL name: attach a raw data buffer to the request and allocate it
long long AI_CRequest_SetRawData_82A9C5E8(char* pThis, void* pBuffer, void* pArg, int nSize)
{
    if (pBuffer == 0)
    {
        return -1100;
    }
    *(void**)(pThis + 0x2C) = pBuffer;
    *(int*)(pThis + 0x48) = nSize;
    sub_82A9FD38(pBuffer, pThis);
    if (sub_82A9BCE8(pThis, pArg) == 0)
    {
        return 0;
    }
    return sub_82A9B068(pThis, -99, Glob_820602E4);
}

extern void sub_82A9F438(void* pReq, void* pA, void* pB);
extern void sub_82AA0458(void* pReq, void* pA, void* pB, void* pC, void* pD, void* pE);
extern void sub_82A9C0D0(void* pReq, int nStatus); // CRequest::SetStatus
extern void sub_8294EF18(int nLevel, int nTag, const char* pFmt, ...);
extern const char Glob_82060D10[]; // "Created request successfully."
extern const char Glob_82061138[]; // "Created Request successfully."

// retail 82A9F840 - PROVISIONAL name: build a LocateService request (0x100-byte raw buffer, SKU name/version)
long long AI_CRequestLocateService_Create_82A9F840(char* pThis, void* pBuffer, void* pSkuName, void* pSkuVersion)
{
    if (pBuffer == 0 || pSkuName == 0 || pSkuVersion == 0)
    {
        return -1100;
    }
    if (AI_CRequest_SetRawData_82A9C5E8(pThis, pBuffer, (void*)0x100, 0x100) != 0)
    {
        return -1097;
    }
    sub_82A9F438(pThis, pSkuName, pSkuVersion);
    sub_82A9C0D0(pThis, 2);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060D10);
    return 0;
}

// retail 82AA0760 - PROVISIONAL name: build an OpenSession request (0x200-byte raw buffer)
long long AI_CRequestOpenSession_Create_82AA0760(char* pThis, void* pBuffer, void* pSkuName, void* pSkuVersion,
                                                 void* pSessionType, void* pArg6, void* pArg7)
{
    if (pBuffer == 0 || pSkuName == 0 || pSkuVersion == 0)
    {
        return -1100;
    }
    // ORIGINAL BUG: the result of the raw-buffer allocation is ignored here (the LocateService variant checks it)
    AI_CRequest_SetRawData_82A9C5E8(pThis, pBuffer, (void*)0x200, 0x200);
    sub_82AA0458(pThis, pSkuName, pSkuVersion, pSessionType, pArg7, pArg6);
    sub_82A9C0D0(pThis, 2);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061138);
    return 0;
}

extern void sub_82AA5DF8(void* pReq, void* pA, void* pB, void* pC, void* pD);

// retail 82AA6BF8 - PROVISIONAL name: build a zone request (0x400-byte raw buffer; zone name, player id, session id)
long long AI_CRequestZone_Create_82AA6BF8(char* pThis, void* pBuffer, void* pZoneName, void* pArg4, void* pArg5,
                                          void* pArg6)
{
    if (pBuffer == 0 || pZoneName == 0)
    {
        return -1100;
    }
    AI_CRequest_SetRawData_82A9C5E8(pThis, pBuffer, (void*)0x100, 0x400);
    sub_82AA5DF8(pThis, pZoneName, pArg4, pArg5, pArg6);
    sub_82A9C0D0(pThis, 2);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061138);
    return 0;
}

extern void sub_82AA7010(void* pReq, void* pA, void* pB, void* pC, void* pD);
extern const char Glob_820624A4[]; // "Created Request Zone=%s"

// retail 82AA7378 - PROVISIONAL name: build a zone request (0x100-byte raw buffer; logs the zone name)
long long AI_CRequestZone_CreateB_82AA7378(char* pThis, void* pBuffer, void* pZoneName, void* pArg4, void* pArg5,
                                           void* pArg6)
{
    if (pBuffer == 0 || pZoneName == 0)
    {
        return -1100;
    }
    AI_CRequest_SetRawData_82A9C5E8(pThis, pBuffer, (void*)0x100, 0x100);
    sub_82AA7010(pThis, pZoneName, pArg4, pArg5, pArg6);
    sub_82A9C0D0(pThis, 2);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_820624A4, pZoneName);
    return 0;
}

extern unsigned sub_82AC3D40(const char* pStr);                     // strlen
extern void sub_82AB6918(void* pDst, const void* pSrc, unsigned n); // memcpy
extern void* (*g_f82BA37F4)(unsigned nSize);                        // SDK allocator hook
extern const char Glob_8206273C[]; // "Could not allocate buffer to store request URL"
extern const char Glob_8206276C[]; // "Created request for %s"

extern void* Vtbl_82062718;
extern void (*g_f82BA37F0)(void* p); // SDK free hook
extern void sub_82A9B490(void* pThis); // CRequest base destructor body

// retail 82AA80D0 - PROVISIONAL name: asset request destructor body (frees the URL buffer at +0x50)
void AI_CRequestAsset_Destruct_82AA80D0(char* pThis)
{
    *(void***)pThis = &Vtbl_82062718;
    if (*(void**)(pThis + 0x50) != 0)
    {
        g_f82BA37F0(*(void**)(pThis + 0x50));
        *(void**)(pThis + 0x50) = 0;
    }
    sub_82A9B490(pThis);
}

// retail 82AA8130 - PROVISIONAL name: copy the request URL into a new buffer at +0x50
void AI_CRequestAsset_SetUrl_82AA8130(char* pThis, const char* pUrl)
{
    unsigned nLen = sub_82AC3D40(pUrl);
    void* pCopy = g_f82BA37F4(nLen + 1);
    *(void**)(pThis + 0x50) = pCopy;
    if (pCopy == 0)
    {
        sub_82A9B068(pThis, -99, Glob_8206273C);
    }
    else
    {
        sub_82AB6918(pCopy, pUrl, nLen + 1);
    }
}

// retail 82AA81A0 - PROVISIONAL name: build an asset download request (URL, 0x20-byte key copy, raw buffer)
long long AI_CRequestAsset_Create_82AA81A0(char* pThis, void* pBuffer, const char* pUrl, const void* pKey, int nSize)
{
    if (pBuffer == 0 || pUrl == 0 || pKey == 0)
    {
        return -100;
    }
    AI_CRequestAsset_SetUrl_82AA8130(pThis, pUrl);
    void* pKeyCopy = g_f82BA37F4(0x20);
    *(void**)(pThis + 0x30) = pKeyCopy;
    if (pKeyCopy == 0)
    {
        return -99;
    }
    sub_82AB6918(pKeyCopy, pKey, 0x20);
    *(int*)(pThis + 0x48) = nSize;
    AI_CRequest_SetRawData_82A9C5E8(pThis, pBuffer, (void*)0x100, nSize);
    sub_82A9C0D0(pThis, 2);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_8206276C, pUrl);
    return 0;
}

extern const char* sub_82AA2B20(const void* pData, unsigned nLen); // MD5 hex digest (returns the global digest buffer)
extern int sub_82AC3DC0(const char* pA, const char* pB, unsigned n);   // strncmp/memcmp
extern const char Glob_82060D68[]; // "Response successfully read and parsed."
extern const char Glob_82062784[]; // "Expected md5 does not match actual md5"
extern const char Glob_820627AC[]; // "Expected size(%d) does not match actual size(%d)"

// retail 82AA8268 - PROVISIONAL name: verify the downloaded asset's size (+0x48 expected, +0x24 actual) and md5 (+0x30)
int AI_CRequestAsset_Verify_82AA8268(char* pThis)
{
    int nActual = *(int*)(pThis + 0x24);
    int nExpected = *(int*)(pThis + 0x48);
    if (nExpected != nActual)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_820627AC, nExpected, nActual);
        return 0;
    }
    const char* pDigest = sub_82AA2B20(*(const void**)(pThis + 0x1C), nActual);
    if (sub_82AC3DC0(*(const char**)(pThis + 0x30), pDigest, 0x20) != 0)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82062784);
        return 0;
    }
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060D68);
    return 1;
}

extern void* sub_82A9B0C0(void* pThis, const char* pName); // CMassiveObject base ctor
extern void* Vtbl_8205FF74;

// retail 82A9B408 - PROVISIONAL name: CRequest::CRequest(int nState, const char* pName)
int* AI_CRequest_Construct_82A9B408(int* pThis, int nState, const char* pName)
{
    sub_82A9B0C0(pThis, pName);
    pThis[5] = nState;
    pThis[6] = 1;
    *(void***)pThis = &Vtbl_8205FF74;
    pThis[7] = 0;
    pThis[8] = 0;
    pThis[9] = 0;
    pThis[10] = 0;
    pThis[0xB] = 0;
    pThis[0xC] = 0;
    *(__int64*)(pThis + 0xE) = 0;
    pThis[0x10] = 0;
    pThis[0x11] = 1;
    pThis[0x12] = 0x32;
    return pThis;
}

extern void sub_82A9AFD0(void* pThis); // CMassiveObject destructor body

// retail 82A9B490 - PROVISIONAL name: CRequest destructor body (frees the data buffer at +0x1C if owned (+0x44) and the key buffer at +0x30)
void AI_CRequest_Destruct_82A9B490(char* pThis)
{
    *(void***)pThis = &Vtbl_8205FF74;
    if (*(void**)(pThis + 0x1C) != 0 && *(int*)(pThis + 0x44) != 0)
    {
        g_f82BA37F0(*(void**)(pThis + 0x1C));
        *(void**)(pThis + 0x1C) = 0;
    }
    if (*(void**)(pThis + 0x30) != 0)
    {
        g_f82BA37F0(*(void**)(pThis + 0x30));
        *(void**)(pThis + 0x30) = 0;
    }
    sub_82A9AFD0(pThis);
}

extern char g_f82D2B1B8[]; // PROVISIONAL: marker string searched for in the response
extern void* sub_82AA3160(void* pData, int nSize, const char* pNeedle, unsigned nNeedleLen); // PROVISIONAL: extract the value following the marker (heap copy)
extern int sub_82AC3DC0(const char* pA, const char* pB, unsigned n);

// retail 82A9B748 - PROVISIONAL name: check the response's embedded hash against the request key (+0x30)
bool AI_CRequest_CheckResponseHash_82A9B748(char* pThis)
{
    unsigned nLen = sub_82AC3D40(g_f82D2B1B8);
    void* pValue = sub_82AA3160(*(void**)(pThis + 0x1C), *(int*)(pThis + 0x24), g_f82D2B1B8, nLen);
    bool bMatch;
    if (pValue == 0)
    {
        bMatch = false;
    }
    else
    {
        bMatch = sub_82AC3DC0(*(const char**)(pThis + 0x30), (const char*)pValue, 0x14) == 0;
        g_f82BA37F0(pValue);
    }
    return bMatch;
}

// retail 82A9F0F8 - PROVISIONAL name/owner: scalar deleting destructor of a CRequest subclass (vtable 82060BC8, slot 0)
extern void* Vtbl_82060BC8;
extern void sub_82A9B0A0(void* p);   // operator delete (SDK free)
int* AI_CRequestSub_DeletingDtor_82A9F0F8(int* pThis, unsigned nFlags)
{
    *(void***)pThis = &Vtbl_82060BC8;
    AI_CRequest_Destruct_82A9B490((char*)pThis);
    if ((nFlags & 1) != 0)
        sub_82A9B0A0(pThis);
    return pThis;
}

extern int sub_82A9C5E8(void* pThis, unsigned pListener, int nSendSize, int nRecvSize);  // CRequest init (allocates raw buffer)
extern void sub_82A9F230(void* pThis);                                                   // write CloseSession request body
extern void sub_82A9C0D0(void* pThis, int nStatus);                                      // CRequest::SetStatus

// retail 82A9F2B0 - PROVISIONAL name: CRequestCloseSession::Create(pListener)
int AI_CRequestCloseSession_Create_82A9F2B0(void* pThis, unsigned pListener)
{
    if (pListener == 0)
        return -1100;
    sub_82A9C5E8(pThis, pListener, 0x100, 0x100);
    sub_82A9F230(pThis);
    sub_82A9C0D0(pThis, 2);
    return 0;
}

extern void* Vtbl_82060C10;

// retail 82A9F310 - CRequestLocateService::CRequestLocateService
int* AI_CRequestLocateService_Construct_82A9F310(int* pThis)
{
    AI_CRequest_Construct_82A9B408(pThis, 0x11, "RequestLocateService");
    *(void***)pThis = &Vtbl_82060C10;
    pThis[0x14] = 0;
    pThis[0x15] = 0;
    pThis[0x16] = 0;
    pThis[0x17] = 0;
    pThis[0x18] = 0;
    pThis[0x19] = 0;
    pThis[0x1A] = 0;
    pThis[0x1B] = 0;
    *(unsigned long long*)(pThis + 0x1C) = 0;
    *(unsigned short*)(pThis + 0x1E) = 0;
    *((char*)pThis + 0x7A) = 0;
    return pThis;
}

extern void sub_82A9B290(void* pList);
extern unsigned sub_82A9B2C8(void* pList);
extern void sub_82A9B2A0(void* pList);
extern int sub_82A9B218(void* pList, void* pNode);          // CRequestList::Add
extern void* sub_82A9EF90(unsigned nSize);                  // CRequestNode::operator new
extern void* sub_82A9EF68(void* pNode, unsigned pItem);     // CRequestNode ctor

// retail 82A9F730 - PROVISIONAL name: CRequestLocateService::CopyAddressList - copy the located address list (+0x50) into pDest
void AI_CRequestLocateService_CopyAddressList_82A9F730(char* pThis, char* pDest)
{
    if (pDest == 0)
        return;
    sub_82A9B290(pDest);
    char* pSrc = pThis + 0x50;
    sub_82A9B290(pSrc);
    while (*(int*)(pThis + 0x58) != 0)
    {
        void* pNode = sub_82A9EF90(0xC);
        void* pInit = 0;
        if (pNode != 0)
            pInit = sub_82A9EF68(pNode, sub_82A9B2C8(pSrc));
        sub_82A9B218(pDest, pInit);
        sub_82A9B2A0(pSrc);
    }
}

// retail 82A9F7B8 - PROVISIONAL name: CRequestLocateService::CopyPortList - copy the list at +0x60 into pDest
void AI_CRequestLocateService_CopyPortList_82A9F7B8(char* pThis, char* pDest)
{
    if (pDest == 0)
        return;
    sub_82A9B290(pDest);
    char* pSrc = pThis + 0x60;
    sub_82A9B290(pSrc);
    while (*(int*)(pThis + 0x68) != 0)
    {
        void* pNode = sub_82A9EF90(0xC);
        void* pInit = 0;
        if (pNode != 0)
            pInit = sub_82A9EF68(pNode, sub_82A9B2C8(pSrc));
        sub_82A9B218(pDest, pInit);
        sub_82A9B2A0(pSrc);
    }
}

extern void sub_82A9F438(void* pThis, unsigned pSkuName, unsigned pSkuVersion);  // write LocateService request body
extern void sub_8294EF18(int nLevel, int nTag, const char* pFmt, ...);

// retail 82A9F840 - PROVISIONAL name: CRequestLocateService::Create(pListener, pSkuName, pSkuVersion)
int AI_CRequestLocateService_Create_82A9F840(char* pThis, unsigned pListener, unsigned pSkuName, unsigned pSkuVersion)
{
    if (pListener == 0 || pSkuName == 0 || pSkuVersion == 0)
        return -1100;
    if (sub_82A9C5E8(pThis, pListener, 0x100, 0x100) != 0)
        return -1097;
    sub_82A9F438(pThis, pSkuName, pSkuVersion);
    sub_82A9C0D0(pThis, 2);
    sub_8294EF18(5, *(int*)(pThis + 0xC), "Created request successfully.");
    return 0;
}

// retail 82AA01B8 - PROVISIONAL name/owner (likely CRequestOpenSession, vtable 82060F14): scalar deleting destructor
extern void* Vtbl_82060F14;
int* AI_CRequestOpenSession_DeletingDtor_82AA01B8(int* pThis, unsigned nFlags)
{
    *(void***)pThis = &Vtbl_82060F14;
    AI_CRequest_Destruct_82A9B490((char*)pThis);
    if ((nFlags & 1) != 0)
        sub_82A9B0A0(pThis);
    return pThis;
}

extern void sub_82AA0458(void* pThis, unsigned pSkuName, unsigned pSkuVersion, int nArg4, int nArg6, int nArg5);  // write OpenSession request body

// retail 82AA0760 - PROVISIONAL name: CRequestOpenSession::Create(pListener, pSkuName, pSkuVersion, a4, a5, a6)
int AI_CRequestOpenSession_Create_82AA0760(char* pThis, unsigned pListener, unsigned pSkuName, unsigned pSkuVersion, int nArg4, int nArg5, int nArg6)
{
    if (pListener == 0 || pSkuName == 0 || pSkuVersion == 0)
        return -1100;
    sub_82A9C5E8(pThis, pListener, 0x200, 0x200);
    sub_82AA0458(pThis, pSkuName, pSkuVersion, nArg4, nArg6, nArg5);
    sub_82A9C0D0(pThis, 2);
    sub_8294EF18(5, *(int*)(pThis + 0xC), "Created Request successfully.");
    return 0;
}

extern int sub_82A9C488(char* pThis);                  // CRequest::ConsumeEndMarker
extern unsigned char sub_82A9B7E0(char* pThis);        // peek next byte (1-arg call site)
extern unsigned int sub_82A9B8B0(char* pThis);         // CRequest::ReadU32
extern int sub_82A9BBD0(char* pThis, unsigned char nId); // CRequest::SkipUnknownBlock
extern void sub_82A9C4D8(char* pThis);                 // CRequest::SkipLengthPrefixed

// retail 82A9F150 - PROVISIONAL name: parse a response block (marker 0xD2) containing exactly one 0x1E entry, then verify the hash
bool AI_CRequest_ParseResponseBlock_82A9F150(char* pThis)
{
    unsigned char nCount = 0;
    *(int*)(pThis + 0x20) = 0;
    if (sub_82A9C488(pThis) == 0)
        return false;
    if (sub_82A9B7E0(pThis) != 0xD2)
        return false;
    unsigned int nSize = sub_82A9B8B0(pThis);
    int nStart = *(int*)(pThis + 0x20);
    while ((unsigned int)(*(int*)(pThis + 0x20) - nStart) < nSize)
    {
        unsigned char nId = sub_82A9B7E0(pThis);
        if (nId == 0x1E)
        {
            sub_82A9C4D8(pThis);
            // PROVISIONAL: call target/arguments (this, [this+0x30], 0x14) as seen in retail asm; treated as the logger symbol
            sub_8294EF18((int)pThis, *(int*)(pThis + 0x30), (const char*)0x14);
            nSize -= 0x16;
            nCount++;
        }
        else if (sub_82A9BBD0(pThis, nId) == 0)
        {
            return false;
        }
    }
    if (nCount != 1)
        return false;
    return AI_CRequest_CheckResponseHash_82A9B748(pThis) != 0;
}

extern unsigned short sub_82A9B828(char* pThis);            // CRequest::ReadU16
extern void* sub_82A9B0C0(void* pThis, const char* pName);  // CMassiveObject ctor
extern const char Glob_82060CEC[]; // "Reading Port Assignment Block..."
extern const char Glob_82060CD8[]; // "Block Length: %d"
extern const char Glob_82060C00[]; // "CPortIndexPair"
extern const char Glob_82060C78[]; // "Reading Impression Server Port:%u"
extern const char Glob_82060C94[]; // "Reading Media Server Port:%u"
extern const char Glob_82060CB4[]; // "Reading Zone Server Port:%u"
extern void* Vtbl_82060EDC;

// PROVISIONAL helper (inlined in retail 82A9F4F0): read a u16 port and append a CPortIndexPair of the given type to the list at +0x60
static void AddPortPair(char* pThis, int nType, const char* pLogFmt)
{
    char* pPair = (char*)sub_82A9EF90(0x18);
    if (pPair != 0)
    {
        unsigned short nPort = sub_82A9B828(pThis);
        sub_82A9B0C0(pPair, Glob_82060C00);
        *(void***)pPair = &Vtbl_82060EDC;
        *(unsigned short*)(pPair + 0x16) = nPort;
        *(unsigned char*)(pPair + 0x14) = (unsigned char)nType;
    }
    void* pNode = sub_82A9EF90(0xC);
    void* pInit = 0;
    if (pNode != 0)
        pInit = sub_82A9EF68(pNode, (unsigned)pPair);
    sub_82A9B218(pThis + 0x60, pInit);
    sub_8294EF18(5, *(int*)(pThis + 0xC), pLogFmt, *(unsigned short*)(pPair + 0x16));
}

// retail 82A9F4F0 - PROVISIONAL name: parse the port assignment block (impression/media/zone server ports) into the +0x60 list
int AI_CRequestLocateService_ReadPortBlock_82A9F4F0(char* pThis)
{
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060CEC);
    unsigned int nSize = sub_82A9B8B0(pThis);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060CD8, nSize);
    int nStart = *(int*)(pThis + 0x20);
    if (nSize != 0)
    {
        do
        {
            unsigned char nId = sub_82A9B7E0(pThis);
            if (nId == 0x49)
                AddPortPair(pThis, 3, Glob_82060C78);
            else if (nId == 0x4A)
                AddPortPair(pThis, 4, Glob_82060C94);
            else if (nId == 0x4B)
                AddPortPair(pThis, 5, Glob_82060CB4);
            else
            {
                int nOk = sub_82A9BBD0(pThis, nId);
                if (nOk == 0)
                    return nOk;
            }
        } while ((unsigned int)(*(int*)(pThis + 0x20) - nStart) < nSize);
    }
    return 1;
}
