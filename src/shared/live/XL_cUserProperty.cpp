// PROVISIONAL file and class names: async wrappers that push a user context / property (log strings
// "Begin updating context" / "Begin updating property").
#include <xtl.h>
#include <cstring>
#include "XL_cLive.h"

extern char* sub_8241C7FC_Instance(); // Live singleton; signed-in user index at +0x10

class cStandInUserContext
{
public:
    bool Update(XOVERLAPPED* pOverlapped);
    char m_Unknown00[8];
    DWORD m_dwContextId; // +0x08
    DWORD m_dwValue;     // +0x0C
};

// retail 82423EE8
bool cStandInUserContext::Update(XOVERLAPPED* pOverlapped)
{
    Live::Log(L"Begin updating context");
    memset(pOverlapped, 0, sizeof(XOVERLAPPED));
    DWORD nUser = *(DWORD*)(sub_8241C7FC_Instance() + 0x10);
    DWORD dwResult = XUserSetContextEx(nUser, m_dwContextId, m_dwValue, pOverlapped);
    return dwResult == ERROR_SUCCESS || dwResult == ERROR_IO_PENDING;
}

class cStandInUserProperty
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual DWORD GetDataSize();    // slot 0x28
    virtual const void* GetData();  // slot 0x2C
    bool Update(XOVERLAPPED* pOverlapped);
    char m_Unknown04[8];
    DWORD m_dwPropertyId; // +0x0C
};

// retail 82423F78
bool cStandInUserProperty::Update(XOVERLAPPED* pOverlapped)
{
    Live::Log(L"Begin updating property");
    memset(pOverlapped, 0, sizeof(XOVERLAPPED));
    DWORD nUser = *(DWORD*)(sub_8241C7FC_Instance() + 0x10);
    const void* pData = GetData();
    DWORD nSize = GetDataSize();
    DWORD dwResult = XUserSetPropertyEx(nUser, m_dwPropertyId, nSize, pData, pOverlapped);
    return dwResult == ERROR_SUCCESS || dwResult == ERROR_IO_PENDING;
}
