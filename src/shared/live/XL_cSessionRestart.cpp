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

namespace Live
{

typedef cStreamRefCounted cRestartRefCounted;

// PROVISIONAL name: stand-in for an accepted connection (0x70 bytes)
class cRestartConnection : public cRestartRefCounted
{
public:
    virtual void Unknown04();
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

} // namespace Live
