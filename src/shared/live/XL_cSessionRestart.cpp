// z:\rtw\depts\prog\libraries\shared\live\XL_cSessionRestart.cpp (path from retail string at 820AB7C8)
#include <xtl.h>
#include <string>
#include <vector>
#include <string.h>
#include "live/XL_cLive.h"
#include "live/utility/XL_U_cUpdate.h"
#include "live/utility/XL_U_cStream.h"
#include "fundamental/Memory.h"

extern void sub_8245B9B8(void* pHolder); // releases the reference held at +4
extern char* sub_823C65A0();                                           // retail 823C65A0 (cSingleton<cLive>::Instance)
extern int sub_82418938(char* pLive);                                  // retail 82418938 (local player sign-in state)
extern void* sub_8243AD40(void* pOut, void* pSessionInfo, int nFlag);  // retail 8243AD40 (XL_cPeerAddress constructor)
extern void* sub_8243BC68(void* pThis, void* pAddress, int nPort, int nFlag); // retail 8243BC68 (stream connection constructor)
extern unsigned sub_82744B50(int nUser, void* pXuid);                  // retail 82744B50 (MapErrorCode)
extern void sub_824184E0(void* pOutString, char* pLive);               // retail 824184E0 (cLocalPlayer::Name into a wstring)


namespace Live
{

typedef cStreamRefCounted cRestartRefCounted;

// PROVISIONAL name: stand-in for an accepted connection (0x70 bytes)
class cRestartConnection : public cRestartRefCounted
{
public:
    virtual void Write(const void* pData, unsigned int nSize); // +0x04
    virtual void Read(void* pOut, unsigned int nSize); // +0x08
    virtual bool HasData(unsigned int nSize);          // +0x0C
    virtual bool IsFinished(); // +0x10
    char m_Unknown08[0x10 - 0x08];
    int m_nState;              // +0x10
};

// PROVISIONAL name: counted reference holder (vtable 820ACE24)
class cRestartHolder
{
public:
    cRestartHolder() : m_pObject(0) {}
    cRestartHolder(const cRestartHolder& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            ++m_pObject->m_nRefCount;
    }
    cRestartHolder& operator=(const cRestartHolder& other)
    {
        Reset(other.m_pObject);
        return *this;
    }
    virtual ~cRestartHolder() { sub_8245B9B8(this); }
    void Reset(cRestartRefCounted* pObject)
    {
        sub_8245B9B8(this);
        m_pObject = pObject;
        if (pObject)
            ++pObject->m_nRefCount;
    }
    cRestartRefCounted* m_pObject; // +0x04
};

typedef std::vector<cRestartHolder, Fun_Runtime::cAllocator<cRestartHolder, eMem_XboxLive> > tRestartHolderVector;

// Class name from the source file; member names PROVISIONAL.
class cSessionRestart : public cRestartRefCounted, public cUpdate
{
public:
    cSessionRestart(const XSESSION_INFO* pSessionInfo); // retail 8241FE98
    virtual ~cSessionRestart();                         // retail 8241FFC0 (deleting)
    virtual void Update();                              // retail 82420090
    // retail 82420358 PROVISIONAL name: reads a request; bDiscard is set when the connection is to be dropped
    bool ReadRequest(cRestartRefCounted* pConnection, std::wstring& sName, bool& bDiscard);
    void DenyRequest(); // retail 82420528 PROVISIONAL name

    XSESSION_INFO m_SessionInfo;       // +0x0C
    cRestartHolder m_Listener;         // +0x48
    tRestartHolderVector m_Unknown50;  // +0x50
    tRestartHolderVector m_Unknown60;  // +0x60
    bool m_bUnknown70;                 // +0x70
    std::wstring m_sUnknown74;         // +0x74
    char m_aUnknown90[0x98 - 0x90];     // +0x90: sent with the restart request
    cRestartHolder m_Connection;       // +0x98
};

// retail 8241FE98
cSessionRestart::cSessionRestart(const XSESSION_INFO* pSessionInfo)
{
    memcpy(&m_SessionInfo, pSessionInfo, sizeof(XSESSION_INFO));
    m_bUnknown70 = false;
    Log(L"Begin listening for server restart requests");
    cStreamListener* pListener = new((eMemType)0, __FILE__, 0x28) cStreamListener;
    if (pListener)
        pListener->Listen(0x1F04);
    m_Listener.Reset(pListener);
}

// retail 8241FFC0 (deleting)
cSessionRestart::~cSessionRestart()
{
}

// retail 82420358
bool cSessionRestart::ReadRequest(cRestartRefCounted* pRequest, std::wstring& sName, bool& bDiscard)
{
    cRestartConnection* pConnection = (cRestartConnection*)pRequest;
    if (pConnection->m_nState == 4)
        bDiscard = true;
    static const wchar_t s_szRequest[] = L"RestartGame";
    size_t nLength = wcslen(s_szRequest);
    if (!pConnection->HasData((unsigned int)(nLength + 0x14) * 2))
        return false;
    wchar_t* pReceived = new((eMemType)0, __FILE__, 0x7c) wchar_t[nLength];
    unsigned int nSize = (unsigned int)nLength * 2;
    pConnection->Read(pReceived, nSize);
    pConnection->Read(m_aUnknown90, 8);
    wchar_t szName[0x10];
    pConnection->Read(szName, 0x20);
    szName[0xF] = 0;
    sName.assign(std::wstring(szName));
    bool bMatches = memcmp(pReceived, s_szRequest, nSize) == 0;
    if (pReceived != 0)
    {
        Fun_Runtime::cMemoryBlock block(pReceived, (Fun_Runtime::eMemCtorType)2);
        block.Deallocate();
    }
    if (bMatches)
        return true;
    bDiscard = true;
    return false;
}

// retail 82420528 - PROVISIONAL name: answers the pending request with "Denied" and parks the connection in the second list (kept to 2 entries)
void cSessionRestart::DenyRequest()
{
    if (m_Connection.m_pObject == 0)
    {
        m_bUnknown70 = false;
        return;
    }
    static const wchar_t s_szDenied[] = L"Denied";
    ((cRestartConnection*)m_Connection.m_pObject)->Write(s_szDenied, (unsigned int)wcslen(s_szDenied) * 2);
    if (m_Unknown60.size() >= 2)
        m_Unknown60.pop_back();
    m_Unknown60.push_back(m_Connection);
    m_Connection.Reset(0);
    m_bUnknown70 = false;
}

// retail 82420090
void cSessionRestart::Update()
{
    if (m_Connection.m_pObject == 0)
    {
        while (m_Unknown50.size() < 1)
        {
            cRestartHolder accepted;
            accepted.Reset((cRestartConnection*)((cStreamListener*)m_Listener.m_pObject)->Accept());
            if (accepted.m_pObject == 0)
                break;
            m_Unknown50.push_back(accepted);
        }
    }
    if (m_Connection.m_pObject == 0)
    {
        for (tRestartHolderVector::iterator it = m_Unknown50.begin(); it != m_Unknown50.end(); ++it)
        {
            std::wstring sName;
            bool bDiscard = false;
            if (ReadRequest(it->m_pObject, sName, bDiscard))
            {
                m_bUnknown70 = true;
                m_sUnknown74.assign(sName);
                m_Connection = *it;
                m_Unknown50.erase(it);
                break;
            }
            if (bDiscard)
            {
                m_Unknown50.erase(it);
                break;
            }
        }
    }
    cRestartConnection* pConnection = (cRestartConnection*)m_Connection.m_pObject;
    if (pConnection != 0 && pConnection->m_nState == 4)
        m_Connection.Reset(0);
    for (tRestartHolderVector::iterator it = m_Unknown60.begin(); it != m_Unknown60.end(); ++it)
    {
        cRestartConnection* pOther = (cRestartConnection*)it->m_pObject;
        bool bDone = pOther->m_nState == 4;
        if (pOther->IsFinished())
            bDone = true;
        if (bDone)
        {
            m_Unknown60.erase(it);
            break;
        }
    }
}

// retail 824206F0 - PROVISIONAL name: client side of the restart handshake (class not modelled; this+4 = session info,
// +0x40 retry countdown, +0x44 connection holder, +0x4C set once the server answered "Denied").
void sub_824206F0(char* pThis)
{
    char* pLive = sub_823C65A0();
    if (sub_82418938(pLive) != 2)
    {
        sub_8245B9B8(pThis + 0x44);
        *(void**)(pThis + 0x48) = 0;
        return;
    }
    if (*(int*)(pThis + 0x40) == 0)
    {
        sub_8245B9B8(pThis + 0x44);
        *(void**)(pThis + 0x48) = 0;
    }
    else
    {
        --*(int*)(pThis + 0x40);
    }
    if (*(char**)(pThis + 0x48) != 0 && *(int*)(*(char**)(pThis + 0x48) + 0x10) == 4)
    {
        sub_8245B9B8(pThis + 0x44);
        *(void**)(pThis + 0x48) = 0;
    }
    if (*(void**)(pThis + 0x48) == 0)
    {
        char* pMem = new((eMemType)0, __FILE__, 0xE1) char[0x70];
        void* pConnection = 0;
        if (pMem != 0)
        {
            char aAddress[0x20];
            void* pAddress = sub_8243AD40(aAddress, pThis + 4, 1);
            pConnection = sub_8243BC68(pMem, pAddress, 0x1F04, 1);
        }
        sub_8245B9B8(pThis + 0x44);
        *(void**)(pThis + 0x48) = pConnection;
        if (pConnection != 0)
            ++((cRestartRefCounted*)pConnection)->m_nRefCount;
        *(int*)(pThis + 0x40) = 900;
        cRestartConnection* pRequest = (cRestartConnection*)*(void**)(pThis + 0x48);
        static const wchar_t s_szRequest[] = L"RestartGame";
        pRequest->Write(s_szRequest, (unsigned int)wcslen(s_szRequest) * 2);
        unsigned char aXuid[8];
        sub_82744B50(*(int*)(sub_823C65A0() + 0x10), aXuid);
        pRequest->Write(aXuid, 8);
        char aName[sizeof(std::wstring)];
        sub_824184E0(aName, sub_823C65A0());
        wchar_t szName[0x10];
        wcsncpy(szName, ((std::wstring*)aName)->c_str(), 0xF);
        pRequest->Write(szName, 0x20);
        Log(L"Sending server restart request to session %d", *(unsigned __int64*)(pThis + 4));
        ((std::wstring*)aName)->~basic_string();
    }
    if (*(void**)(pThis + 0x48) != 0)
    {
        cRestartConnection* pReply = (cRestartConnection*)*(void**)(pThis + 0x48);
        static const wchar_t s_szDenied[] = L"Denied";
        unsigned int nSize = (unsigned int)wcslen(s_szDenied) * 2;
        if (pReply->HasData(nSize))
        {
            char* pReceived = new((eMemType)0, __FILE__, 0xFB) char[nSize];
            pReply->Read(pReceived, nSize);
            bool bDenied = memcmp(pReceived, s_szDenied, nSize) == 0;
            if (bDenied)
            {
                *(bool*)(pThis + 0x4C) = true;
                sub_8245B9B8(pThis + 0x44);
                *(void**)(pThis + 0x48) = 0;
            }
            if (pReceived != 0)
            {
                Fun_Runtime::cMemoryBlock block(pReceived, (Fun_Runtime::eMemCtorType)2);
                block.Deallocate();
            }
        }
    }
}

} // namespace Live

// ---- adjustor thunk (secondary vtable 820ACFF0 slot 1; PROVISIONAL name): cUpdate sub-object at +8 -> deleting destructor ----
extern char* sub_8241FFC0(char* pThis, unsigned flags);

// retail 8245D698
char* cSessionRestart_DtorThunk_8245D698(char* pThis, unsigned flags)
{
    return sub_8241FFC0(pThis - 8, flags);
}
