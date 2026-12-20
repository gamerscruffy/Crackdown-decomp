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

extern char* sub_82A9C538(char* pThis);                        // CRequest::ReadString
extern unsigned __int64 sub_82A9B938(char* pThis);             // CRequest::ReadU64 (server time)
extern void* sub_82ABB658(unsigned nSize);                     // SDK allocator
extern void AI_CAddressIndexPair_Construct_82AA0010(int* pThis, const char* pAddress, unsigned char nIndex);
extern const char Glob_82060EBC[]; // "Reading Response..."
extern const char Glob_82060EAC[]; // "Block ID: %d"
extern const char Glob_82060E70[]; // "Block ID of %d is not correct.  Assuming its an error block."
extern const char Glob_82060E50[]; // "Reading Auto Reporting Time:%u"
extern const char Glob_82060E28[]; // "Reading Server Configurable Options:%u"
extern const char Glob_82060E10[]; // "Reading Server Time:%lu"
extern const char Glob_82060DF0[]; // "Reading Impression Server:%s"
extern const char Glob_82060DD8[]; // "Reading Media Server:%s"
extern const char Glob_82060DC0[]; // "Reading Zone Server:%s"
extern const char Glob_82060D90[]; // "Response contains all of the required fields."
extern const char Glob_82060D30[]; // "Response does not contain all of the required fields."

// PROVISIONAL helper (inlined in retail 82A9F8D0): read a server-address string, build a CAddressIndexPair of the given type and append it to the list at +0x50
static void AddServerAddress(char* pThis, int nType, const char* pLogFmt)
{
    char* pStr = sub_82A9C538(pThis);
    int* pPair = (int*)sub_82ABB658(0x1C);
    if (pPair != 0)
        AI_CAddressIndexPair_Construct_82AA0010(pPair, pStr, (unsigned char)nType);
    void* pNode = sub_82ABB658(0xC);
    if (pNode != 0)
        pNode = sub_82A9EF68(pNode, (unsigned)pPair);
    sub_82A9B218(pThis + 0x50, pNode);
    sub_8294EF18(5, *(int*)(pThis + 0xC), pLogFmt, *(int*)((char*)pPair + 0x18));
    if (pStr != 0)
        g_f82BA37F0(pStr);
}

// retail 82A9F8D0 - PROVISIONAL name: read and validate the locate-service response block (0xCA)
int AI_CRequestLocateService_ReadResponse_82A9F8D0(char* pThis)
{
    char nFound = 0;
    *(int*)(pThis + 0x20) = 0;
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060EBC);
    if (sub_82A9C488(pThis) == 0)
        return 0;
    char nBlock = (char)sub_82A9B7E0(pThis);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060EAC, nBlock);
    if (nBlock != (char)0xCA)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82060E70, nBlock);
        return 0;
    }
    unsigned int nSize = sub_82A9B8B0(pThis);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060CD8, nSize);
    unsigned int nStart = *(unsigned int*)(pThis + 0x20);
    if (nSize != 0)
    {
        do
        {
            unsigned char nId = sub_82A9B7E0(pThis);
            if (nId == 0x0D)
            {
                unsigned char nTime = sub_82A9B7E0(pThis);
                *(unsigned char*)(pThis + 0x7A) = nTime;
                sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060E50, (unsigned short)nTime);
            }
            else if (nId == 0x22)
                AddServerAddress(pThis, 5, Glob_82060DF0);
            else if (nId == 0x2D)
                AddServerAddress(pThis, 4, Glob_82060DD8);
            else if (nId == 0x3A)
            {
                unsigned short nOptions = sub_82A9B828(pThis);
                *(unsigned short*)(pThis + 0x78) = nOptions;
                sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060E28, nOptions);
            }
            else if (nId == 0x3B)
            {
                unsigned __int64 nTime = sub_82A9B938(pThis);
                *(unsigned __int64*)(pThis + 0x70) = nTime;
                sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060E10, (unsigned int)nTime);
                nFound++;
            }
            else if (nId == 0x48)
                AddServerAddress(pThis, 3, Glob_82060DC0);
            else
            {
                int nOk;
                if (nId == 0xE1)
                    nOk = AI_CRequestLocateService_ReadPortBlock_82A9F4F0(pThis);
                else
                    nOk = sub_82A9BBD0(pThis, nId);
                if (nOk == 0)
                    return 0;
            }
        } while (*(unsigned int*)(pThis + 0x20) - nStart < nSize);
    }
    if (nFound == 1)
    {
        int nTag = *(int*)(pThis + 0xC);
        sub_8294EF18(5, nTag, Glob_82060D90);
        sub_8294EF18(5, nTag, Glob_82060D68);
        return 1;
    }
    sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82060D30);
    return 0;
}

extern void sub_82A9C380(void* pThis, unsigned nValue, int bPrepend); // CRequest::AppendU32
extern void sub_82A9C300(void* pThis, unsigned char nByte, int bPrepend); // CRequest::AppendByte
extern unsigned g_f82D2B1E8; // PROVISIONAL: impression update header value A
extern unsigned g_f82D2B1E4; // PROVISIONAL: impression update header value B

// retail 82AA4750 - PROVISIONAL name: CRequestImpressionUpdate::Create(pListener)
int AI_CRequestImpressionUpdate_Create_82AA4750(void* pThis, unsigned pListener)
{
    if (pListener == 0)
        return -1100;
    sub_82A9C5E8(pThis, pListener, 0x200, 0x200);
    sub_82A9C380(pThis, g_f82D2B1E8, 1);
    sub_82A9C300(pThis, 0x2A, 1);
    sub_82A9C380(pThis, g_f82D2B1E4, 1);
    sub_82A9C300(pThis, 0x2B, 1);
    sub_82A9C0D0(pThis, 1);
    return 0;
}

extern void sub_82A9C340(void* pThis, unsigned short nValue, int bPrepend); // CRequest::AppendU16
extern void sub_82A9C3C0(void* pThis, unsigned __int64 nValue, int bPrepend); // CRequest::AppendU64
extern void sub_82A9C428(void* pThis, float fValue, int bPrepend);          // CRequest::AppendFloat

// retail 82AA47F0 - PROVISIONAL name: write one impression record (type 0x2E) into the request and bump the record count (+0x50)
void AI_CRequestImpressionUpdate_WriteRecord_82AA47F0(char* pThis, unsigned char nA, unsigned nB, unsigned nC, unsigned nD,
                                                      unsigned __int64 nE, unsigned __int64 nF, unsigned short nG, float fH, unsigned short nI)
{
    sub_82A9C300(pThis, 0xDF, 0);
    sub_82A9C380(pThis, 0x2E, 0);
    sub_82A9C300(pThis, 0x36, 0);
    sub_82A9C300(pThis, nA, 0);
    sub_82A9C300(pThis, 0x26, 0);
    sub_82A9C380(pThis, nB, 0);
    sub_82A9C300(pThis, 0x15, 0);
    sub_82A9C380(pThis, nC, 0);
    sub_82A9C300(pThis, 0x32, 0);
    sub_82A9C380(pThis, nD, 0);
    sub_82A9C300(pThis, 0x33, 0);
    sub_82A9C3C0(pThis, nE, 0);
    sub_82A9C300(pThis, 0x34, 0);
    sub_82A9C3C0(pThis, nF, 0);
    sub_82A9C300(pThis, 0x35, 0);
    sub_82A9C340(pThis, nG, 0);
    sub_82A9C300(pThis, 0x30, 0);
    sub_82A9C428(pThis, fH, 0);
    sub_82A9C300(pThis, 0x46, 0);
    sub_82A9C340(pThis, nI, 0);
    *(short*)(pThis + 0x50) = *(short*)(pThis + 0x50) + 1;
}

// retail 82AA4980 - PROVISIONAL name: write one impression record (type 0x2B)
void AI_CRequestImpressionUpdate_WriteRecord_82AA4980(char* pThis, unsigned char nA, unsigned nB, unsigned nC, unsigned nD,
                                                      unsigned __int64 nE, unsigned __int64 nF, float fH, unsigned short nI)
{
    sub_82A9C300(pThis, 0xDF, 0);
    sub_82A9C380(pThis, 0x2B, 0);
    sub_82A9C300(pThis, 0x36, 0);
    sub_82A9C300(pThis, nA, 0);
    sub_82A9C300(pThis, 0x26, 0);
    sub_82A9C380(pThis, nB, 0);
    sub_82A9C300(pThis, 0x15, 0);
    sub_82A9C380(pThis, nC, 0);
    sub_82A9C300(pThis, 0x32, 0);
    sub_82A9C380(pThis, nD, 0);
    sub_82A9C300(pThis, 0x33, 0);
    sub_82A9C3C0(pThis, nE, 0);
    sub_82A9C300(pThis, 0x34, 0);
    sub_82A9C3C0(pThis, nF, 0);
    sub_82A9C300(pThis, 0x31, 0);
    sub_82A9C428(pThis, fH, 0);
    sub_82A9C300(pThis, 0x46, 0);
    sub_82A9C340(pThis, nI, 0);
    *(short*)(pThis + 0x50) = *(short*)(pThis + 0x50) + 1;
}

// retail 82AA4AE8 - PROVISIONAL name: write one impression record (type 0x29)
void AI_CRequestImpressionUpdate_WriteRecord_82AA4AE8(char* pThis, unsigned char nA, unsigned nB, unsigned nC, unsigned nD,
                                                      unsigned __int64 nE, unsigned __int64 nF, unsigned short nG, unsigned short nI)
{
    sub_82A9C300(pThis, 0xDF, 0);
    sub_82A9C380(pThis, 0x29, 0);
    sub_82A9C300(pThis, 0x36, 0);
    sub_82A9C300(pThis, nA, 0);
    sub_82A9C300(pThis, 0x26, 0);
    sub_82A9C380(pThis, nB, 0);
    sub_82A9C300(pThis, 0x15, 0);
    sub_82A9C380(pThis, nC, 0);
    sub_82A9C300(pThis, 0x32, 0);
    sub_82A9C380(pThis, nD, 0);
    sub_82A9C300(pThis, 0x33, 0);
    sub_82A9C3C0(pThis, nE, 0);
    sub_82A9C300(pThis, 0x34, 0);
    sub_82A9C3C0(pThis, nF, 0);
    sub_82A9C300(pThis, 0x35, 0);
    sub_82A9C340(pThis, nG, 0);
    sub_82A9C300(pThis, 0x46, 0);
    sub_82A9C340(pThis, nI, 0);
    *(short*)(pThis + 0x50) = *(short*)(pThis + 0x50) + 1;
}

// retail 82AA4C48 - PROVISIONAL name: write one session record (type 0x18) and bump the record count (+0x52)
void AI_CRequestImpressionUpdate_WriteRecord_82AA4C48(char* pThis, unsigned char nA, unsigned nB, unsigned nC,
                                                      unsigned __int64 nE, unsigned short nG)
{
    sub_82A9C300(pThis, 0xE0, 0);
    sub_82A9C380(pThis, 0x18, 0);
    sub_82A9C300(pThis, 0x26, 0);
    sub_82A9C380(pThis, nB, 0);
    sub_82A9C300(pThis, 0x15, 0);
    sub_82A9C380(pThis, nC, 0);
    sub_82A9C300(pThis, 0x33, 0);
    sub_82A9C3C0(pThis, nE, 0);
    sub_82A9C300(pThis, 0x1F, 0);
    sub_82A9C300(pThis, nA, 0);
    sub_82A9C300(pThis, 0x20, 0);
    sub_82A9C340(pThis, nG, 0);
    *(short*)(pThis + 0x52) = *(short*)(pThis + 0x52) + 1;
}

// retail 82AA6FB8 - PROVISIONAL name/owner: scalar deleting destructor of a CRequest subclass (vtable 82062468, slot 0)
extern void* Vtbl_82062468;
int* AI_CRequestSub_DeletingDtor_82AA6FB8(int* pThis, unsigned nFlags)
{
    *(void***)pThis = &Vtbl_82062468;
    AI_CRequest_Destruct_82A9B490((char*)pThis);
    if ((nFlags & 1) != 0)
        sub_82A9B0A0(pThis);
    return pThis;
}

// retail 82AA4DC8 - PROVISIONAL name: parse a response block (marker 0xD4) containing exactly one 0x1E entry, then verify the hash
bool AI_CRequest_ParseResponseBlock_82AA4DC8(char* pThis)
{
    unsigned char nCount = 0;
    *(int*)(pThis + 0x20) = 0;
    if (sub_82A9C488(pThis) == 0)
        return false;
    if (sub_82A9B7E0(pThis) != 0xD4)
        return false;
    unsigned int nSize = sub_82A9B8B0(pThis);
    int nStart = *(int*)(pThis + 0x20);
    while ((unsigned int)(*(int*)(pThis + 0x20) - nStart) < nSize)
    {
        unsigned char nId = sub_82A9B7E0(pThis);
        if (nId == 0x1E)
        {
            sub_82A9C4D8(pThis);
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

// ---- CMassiveBaseObject ctor (name string copy) ----
extern const char Glob_8207CAA8[];
extern void* (*g_pfnRequestAlloc)(int);      // retail 82BA37F4
extern const char* g_pszInvalidBaseObjectName; // retail 82BA36E8 -> "Invalid BaseObject Name"
extern const void* g_vtbl_82A9B1B8_8205FF70;   // PROVISIONAL vtable 8205FF70

int* AI_CMassiveBaseObject_Construct_82A9B0C0(int* pThis, const char* pName)
{
    pThis[0] = (int)&g_vtbl_82A9B1B8_8205FF70;
    pThis[1] = 0;
    pThis[2] = 0;
    pThis[4] = 1;
    const char* pUse = pName;
    if (pName == 0 || sub_82AC3D40(pName) == 0)
        pUse = g_pszInvalidBaseObjectName;
    int nLen = (int)sub_82AC3D40(pUse) + 1;
    char* pBuf = (char*)g_pfnRequestAlloc(nLen);
    pThis[3] = (int)pBuf;
    if (pBuf == 0)
    {
        sub_82A9B068(pThis, -99, Glob_8207CAA8);
        pThis[4] = 0;
        return pThis;
    }
    sub_82AB6918(pBuf, pUse, nLen);
    return pThis;
}

// retail 82AA71D8 - PROVISIONAL name: parse an ExitZone response (block 0xD0 containing exactly one 0x1E HMAC entry), then verify the hash
extern const char Glob_82062484[], Glob_82060F74[], Glob_82060D30[]; // "Reading ExitZone Response...", "Reading HMAC Signature:", "Response does not contain all of the required fields."
bool AI_CRequest_ParseExitZoneResponse_82AA71D8(char* pThis)
{
    unsigned char nCount = 0;
    *(int*)(pThis + 0x20) = 0;
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82062484);
    if (sub_82A9C488(pThis) == 0)
        return false;
    unsigned char nBlock = sub_82A9B7E0(pThis);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060EAC, (int)nBlock);
    if (nBlock != 0xD0)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82060E70, (int)nBlock);
        return false;
    }
    unsigned int nLen = sub_82A9B8B0(pThis);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060CD8, nLen);
    unsigned int nStart = *(unsigned int*)(pThis + 0x20);
    while (nLen != 0)
    {
        unsigned char nId = sub_82A9B7E0(pThis);
        if (nId == 0x1E)
        {
            sub_82A9C4D8(pThis);
            sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060F74);
            sub_8294EF18((int)pThis, *(int*)(pThis + 0x30), (const char*)0x14);
            nLen -= 0x16;
            nCount++;
        }
        else if (sub_82A9BBD0(pThis, nId) == 0)
        {
            return false;
        }
        if (*(unsigned int*)(pThis + 0x20) - nStart >= nLen)
            break;
    }
    if (nCount != 1)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82060D30);
        return false;
    }
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060D90);
    if (AI_CRequest_CheckResponseHash_82A9B748(pThis) == 0)
        return false;
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060D68);
    return true;
}

// retail 82AA5DF8 - PROVISIONAL name: write a zone-name request (0x47 name, 0x2A player id, 0x2B session id, optional bandwidth 0x10/0x11/0x12)
extern void sub_82A9C850(void* pThis, const char* pStr, int bPrepend);             // CRequest::AppendString
extern void sub_82A9C6F0(void* pThis, unsigned char nBlock, int nArg1, int nArg2); // CRequest::Finalize
extern const char Glob_82060C64[], Glob_820620A8[], Glob_82062088[], Glob_82062068[], Glob_82062044[], Glob_82062020[], Glob_82061FFC[];
// 82060C64 "Writing Request...", 820620A8 "Writing Zone Name: %s", 82062088 "Writing Massive Player ID: %d", 82062068 "Writing Massive Session ID: %d",
// 82062044 "Writing Bandwidth Total Size: %d", 82062020 "Writing Bandwidth Total Time: %d", 82061FFC "Writing Bandwidth Total Items: %d"

int AI_CRequest_WriteZoneRequest_82AA5DF8(char* pThis, const char* pZoneName, unsigned nTotalSize, unsigned nTotalTime, unsigned short nTotalItems)
{
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060C64);
    sub_82A9C300(pThis, 0x47, 0);
    sub_82A9C850(pThis, pZoneName, 0);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_820620A8, pZoneName);
    sub_82A9C300(pThis, 0x2A, 0);
    sub_82A9C380(pThis, g_f82D2B1E8, 0);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82062088, g_f82D2B1E8);
    sub_82A9C300(pThis, 0x2B, 0);
    sub_82A9C380(pThis, g_f82D2B1E4, 0);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82062068, g_f82D2B1E4);
    if (nTotalSize != 0 && nTotalTime != 0 && nTotalItems != 0)
    {
        sub_82A9C300(pThis, 0x10, 0);
        sub_82A9C380(pThis, nTotalSize, 0);
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82062044, nTotalSize);
        sub_82A9C300(pThis, 0x11, 0);
        sub_82A9C380(pThis, nTotalTime, 0);
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82062020, nTotalTime);
        sub_82A9C300(pThis, 0x12, 0);
        sub_82A9C340(pThis, nTotalItems, 0);
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061FFC, (int)nTotalItems);
    }
    sub_82A9C6F0(pThis, 0xCD, 1, 1);
    return 1;
}

// retail 82AA7010 - PROVISIONAL name: same body as 82AA5DF8 but finalized with block id 0xCF (ExitZone request)
int AI_CRequest_WriteExitZoneRequest_82AA7010(char* pThis, const char* pZoneName, unsigned nTotalSize, unsigned nTotalTime, unsigned short nTotalItems)
{
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060C64);
    sub_82A9C300(pThis, 0x47, 0);
    sub_82A9C850(pThis, pZoneName, 0);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_820620A8, pZoneName);
    sub_82A9C300(pThis, 0x2A, 0);
    sub_82A9C380(pThis, g_f82D2B1E8, 0);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82062088, g_f82D2B1E8);
    sub_82A9C300(pThis, 0x2B, 0);
    sub_82A9C380(pThis, g_f82D2B1E4, 0);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82062068, g_f82D2B1E4);
    if (nTotalSize != 0 && nTotalTime != 0 && nTotalItems != 0)
    {
        sub_82A9C300(pThis, 0x10, 0);
        sub_82A9C380(pThis, nTotalSize, 0);
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82062044, nTotalSize);
        sub_82A9C300(pThis, 0x11, 0);
        sub_82A9C380(pThis, nTotalTime, 0);
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82062020, nTotalTime);
        sub_82A9C300(pThis, 0x12, 0);
        sub_82A9C340(pThis, nTotalItems, 0);
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061FFC, (int)nTotalItems);
    }
    sub_82A9C6F0(pThis, 0xCF, 1, 1);
    return 1;
}

// retail 82AA0210 - PROVISIONAL name: parse an OpenSession response (block 0xCC with 0x1E HMAC, 0x2A session id, 0x2B player id and 0x47 zone names), then verify the hash
extern const char Glob_82060FA4[], Glob_82060F34[], Glob_82060F54[], Glob_82060F8C[];
extern void (*g_pfnRequestFree)(void*); // retail 82BA37F0
extern int AI_CMassiveClientCore_AddName_82A99620(char* pThis, const char* pName);
extern void* sub_82A99228();
bool AI_CRequest_ParseOpenSessionResponse_82AA0210(char* pThis)
{
    unsigned char nCount = 0;
    *(int*)(pThis + 0x20) = 0;
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060FA4);
    if (sub_82A9C488(pThis) == 0)
        return false;
    unsigned char nBlock = sub_82A9B7E0(pThis);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060EAC, (int)nBlock);
    if (nBlock != 0xCC)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82060E70, (int)nBlock);
        return false;
    }
    unsigned int nLen = sub_82A9B8B0(pThis);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060CD8, nLen);
    unsigned int nStart = *(unsigned int*)(pThis + 0x20);
    if (nLen != 0)
    {
        do
        {
            unsigned char nId = sub_82A9B7E0(pThis);
            if (nId == 0x1E)
            {
                sub_82A9C4D8(pThis);
                sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060F74);
                sub_8294EF18((int)pThis, *(int*)(pThis + 0x30), (const char*)0x14);
                nLen -= 0x16;
                nCount++;
            }
            else if (nId == 0x2A)
            {
                *(unsigned int*)(pThis + 0x50) = sub_82A9B8B0(pThis);
                sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060F34);
                nCount++;
            }
            else if (nId == 0x2B)
            {
                *(unsigned int*)(pThis + 0x54) = sub_82A9B8B0(pThis);
                sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060F54);
                nCount++;
            }
            else if (nId == 0x47)
            {
                char* pName = sub_82A9C538(pThis);
                if (pName != 0)
                {
                    AI_CMassiveClientCore_AddName_82A99620((char*)sub_82A99228(), pName);
                    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060F8C, pName);
                    g_pfnRequestFree(pName);
                }
            }
            else if (sub_82A9BBD0(pThis, nId) == 0)
            {
                return false;
            }
        } while (*(unsigned int*)(pThis + 0x20) - nStart < nLen);
    }
    if (nCount != 3)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82060D30);
        return false;
    }
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060D90);
    if (AI_CRequest_CheckResponseHash_82A9B748(pThis) == 0)
        return false;
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060D68);
    return true;
}

// retail 82AA6C80 - PROVISIONAL name: parse a zone/impression-update response (block 0xCE: 0x01 asset count, 0x25 IE count, 0x1E HMAC, 0xDD IE blocks, 0xDE asset blocks)
extern const char Glob_82060EBC[], Glob_82062438[], Glob_82062448[];
extern char* sub_82AA5FC0(char* pThis);   // PROVISIONAL: read one IE block into a new object
extern char* sub_82AA6640(char* pThis);   // PROVISIONAL: read one asset block into a new object
extern void* sub_82A9EF90(unsigned nSize);
extern void* sub_82A9EF68(void* pNode, void* pValue);

extern unsigned short sub_82A9B828(char* pThis); // CRequest::ReadU16
bool AI_CRequest_ParseUpdateResponse_82AA6C80(char* pThis)
{
    unsigned char nCount = 0;
    *(int*)(pThis + 0x20) = 0;
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060EBC);
    if (sub_82A9C488(pThis) == 0)
        return false;
    unsigned char nBlock = sub_82A9B7E0(pThis);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060EAC, (int)nBlock);
    if (nBlock != 0xCE)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82060E70, (int)nBlock);
        return false;
    }
    unsigned int nLen = sub_82A9B8B0(pThis);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060CD8, nLen);
    unsigned int nStart = *(unsigned int*)(pThis + 0x20);
    unsigned short nIEBlocks = 0;
    unsigned short nAssetBlocks = 0;
    if (nLen != 0)
    {
        do
        {
            unsigned char nId = sub_82A9B7E0(pThis);
            if (nId == 0x01)
            {
                unsigned short nVal = sub_82A9B828(pThis);
                *(unsigned short*)(pThis + 0x74) = nVal;
                sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82062448, (int)nVal);
                nCount++;
            }
            else if (nId == 0x1E)
            {
                sub_82A9C4D8(pThis);
                sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060F74);
                sub_8294EF18((int)pThis, *(int*)(pThis + 0x30), (const char*)0x14);
                nLen -= 0x16;
                nCount++;
            }
            else if (nId == 0x25)
            {
                unsigned short nVal = sub_82A9B828(pThis);
                *(unsigned short*)(pThis + 0x60) = nVal;
                sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82062438, (int)nVal);
                nCount++;
            }
            else if (nId == 0xDD)
            {
                char* pIE = sub_82AA5FC0(pThis);
                if (pIE == 0 || *(int*)(pIE + 0x10) == 0)
                    return false;
                void* pMem = sub_82A9EF90(0xC);
                void* pNode = pMem ? sub_82A9EF68(pMem, pIE) : 0;
                sub_82A9B218(pThis + 0x50, pNode);
                nIEBlocks++;
            }
            else if (nId == 0xDE)
            {
                char* pAsset = sub_82AA6640(pThis);
                if (pAsset == 0 || *(int*)(pAsset + 0x10) == 0)
                    return false;
                void* pMem = sub_82A9EF90(0xC);
                void* pNode = pMem ? sub_82A9EF68(pMem, pAsset) : 0;
                sub_82A9B218(pThis + 0x64, pNode);
                nAssetBlocks++;
            }
            else if (sub_82A9BBD0(pThis, nId) == 0)
            {
                return false;
            }
        } while (*(unsigned int*)(pThis + 0x20) - nStart < nLen);
    }
    if (nCount == 3 && *(short*)(pThis + 0x74) == (short)nAssetBlocks && *(short*)(pThis + 0x60) == (short)nIEBlocks)
    {
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060D90);
        if (AI_CRequest_CheckResponseHash_82A9B748(pThis) == 0)
            return false;
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060D68);
        return true;
    }
    sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82060D30);
    return false;
}
