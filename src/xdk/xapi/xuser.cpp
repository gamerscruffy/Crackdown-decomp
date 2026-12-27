// XDK static library code: XUser wrappers over the XAM message pump. The XDK supplied with the project has no Xbox
// headers, so the public signatures are declared here. PROVISIONAL names for the message structs.
extern "C"
{
typedef unsigned long DWORD;
typedef long HRESULT;
typedef unsigned __int64 XUID;
struct XOVERLAPPED;

DWORD __stdcall GetLastError();                                      // retail 82746048
HRESULT XMsgStartIORequest(DWORD dwApp, DWORD dwMessage, XOVERLAPPED* pOverlapped, void* pBuffer,
                           DWORD cbBuffer);                          // retail 82B670C4 (xam import)
DWORD XamGetSystemVersion();                                         // retail 82B67114 (xam import)
int XamUserGetSigninState(DWORD dwUserIndex);                        // retail 82B670E4 (xam import)
DWORD XamUserCheckPrivilege(DWORD dwUserIndex, DWORD dwPrivilege, int* pfResult); // retail 82B67104 (xam import)

DWORD XamUserGetName(DWORD dwUserIndex, char* szUserName, DWORD cchUserName); // retail 82B670D4 (xam import)

DWORD XVerifySameFamily(DWORD dwTitleId);
DWORD XamUserCreateStatsEnumerator(DWORD dwTitleId, DWORD dwType, XUID qwStart, DWORD dwNumRows, DWORD dwNumStatsSpecs,
                                   const void* pSpecs, DWORD* pcbBuffer, void** ph); // retail 82B67124 (xam import)
DWORD XamUserCreateAchievementEnumerator(DWORD dwTitleId, DWORD dwUserIndex, XUID xuid, DWORD dwDetailFlags,
                                         DWORD dwStartingIndex, DWORD cItem, DWORD* pcbBuffer,
                                         void** ph);                 // retail 82B67154 (xam import)
DWORD XamUserReadTileToTexture(DWORD dwTileType, DWORD dwTitleId, XUID qwItemId, DWORD dwUserIndex, void* pbTexture,
                               DWORD dwRowPitch, DWORD dwHeight, XOVERLAPPED* pOverlapped); // retail 82B67134

struct XUSER_STATS_COLUMN
{
    unsigned short wColumnId;
    unsigned char abValue[0x1C - sizeof(unsigned short)];
};

struct XUSER_STATS_SPEC
{
    DWORD dwViewId;
    DWORD dwNumColumnIds;
    unsigned short rgwColumnIds[64];
};

struct XUSER_ACHIEVEMENTS_MSG
{
    DWORD dwNumAchievements;
    const void* pAchievements;
};

struct XUSER_CONTEXT_MSG
{
    DWORD dwUserIndex;
    XUID xuid;
    DWORD dwContextId;
    DWORD dwContextValue;
};

struct XUSER_PROPERTY_MSG
{
    DWORD dwUserIndex;
    XUID xuid;
    DWORD dwPropertyId;
    DWORD cbValue;
    const void* pvValue;
};

struct XUSER_READSTATS_MSG
{
    DWORD dwTitleId;
    DWORD dwNumXuids;
    const XUID* pXuids;
    DWORD dwNumStatsSpecs;
    const XUSER_STATS_SPEC* pSpecs;
    DWORD cbResults;
    void* pResults;
};

// retail 82744598
DWORD XUserWriteAchievements(DWORD dwNumAchievements, const void* pAchievements, XOVERLAPPED* pOverlapped)
{
    XUSER_ACHIEVEMENTS_MSG msg;
    msg.dwNumAchievements = dwNumAchievements;
    msg.pAchievements = pAchievements;
    if (XMsgStartIORequest(0xFB, 0x000B0008, pOverlapped, &msg, sizeof(msg)) < 0)
        return 0x65B;
    if (pOverlapped == 0)
        return GetLastError() != 0 ? 0x65B : 0;
    return 0x3E5;
}

// retail 82744618
DWORD XUserSetContextEx(DWORD dwUserIndex, DWORD dwContextId, DWORD dwContextValue, XOVERLAPPED* pOverlapped)
{
    XUSER_CONTEXT_MSG msg;
    msg.dwUserIndex = dwUserIndex;
    msg.xuid = 0;
    msg.dwContextId = dwContextId;
    msg.dwContextValue = dwContextValue;
    if (XMsgStartIORequest(0xFB, 0x000B0006, pOverlapped, &msg, sizeof(msg)) < 0)
        return 0x65B;
    if (pOverlapped == 0)
        return GetLastError() != 0 ? 0x65B : 0;
    return 0x3E5;
}

// retail 827446B0
DWORD XUserSetPropertyEx(DWORD dwUserIndex, DWORD dwPropertyId, DWORD cbValue, const void* pvValue,
                         XOVERLAPPED* pOverlapped)
{
    XUSER_PROPERTY_MSG msg;
    msg.dwUserIndex = dwUserIndex;
    msg.xuid = 0;
    msg.dwPropertyId = dwPropertyId;
    msg.cbValue = cbValue;
    msg.pvValue = pvValue;
    if (XMsgStartIORequest(0xFB, 0x000B0007, pOverlapped, &msg, sizeof(msg)) < 0)
        return 0x65B;
    if (pOverlapped == 0)
        return GetLastError() != 0 ? 0x65B : 0;
    return 0x3E5;
}

// retail 82744750; defined here so that xapilib's own xuser.obj is not pulled into the link
DWORD XUserGetName(DWORD dwUserIndex, char* szUserName, DWORD cchUserName)
{
    return XamUserGetName(dwUserIndex, szUserName, cchUserName);
}

// retail 82744758
int XUserGetSigninState(DWORD dwUserIndex)
{
    return XamUserGetSigninState(dwUserIndex);
}

// retail 82744760
DWORD XUserCheckPrivilege(DWORD dwUserIndex, DWORD dwPrivilege, int* pfResult)
{
    if (XamGetSystemVersion() < 0x20096B00)
    {
        if (dwUserIndex == 0xFF)
        {
            for (DWORD i = 0; i < 4; i++)
            {
                if (XamUserGetSigninState(i) == 1)
                {
                    *pfResult = 0;
                    return 0x4DD;
                }
            }
        }
        else if (XamUserGetSigninState(dwUserIndex) == 1)
        {
            *pfResult = 0;
            return 0x4DD;
        }
    }
    return XamUserCheckPrivilege(dwUserIndex, dwPrivilege, pfResult);
}

// retail 827447F0
DWORD XUserReadStats(DWORD dwTitleId, DWORD dwNumXuids, const XUID* pXuids, DWORD dwNumStatsSpecs,
                     const XUSER_STATS_SPEC* pSpecs, DWORD* pcbResults, void* pResults, XOVERLAPPED* pOverlapped)
{
    DWORD cbRequired = (dwNumXuids * 0x34 + 0x10) * dwNumStatsSpecs + 8;
    for (DWORD i = 0; i < dwNumStatsSpecs; i++)
        cbRequired += dwNumXuids * pSpecs[i].dwNumColumnIds * sizeof(XUSER_STATS_COLUMN);

    DWORD cbResults = *pcbResults;
    if (cbRequired > cbResults)
    {
        *pcbResults = cbRequired;
        return 0x7A;
    }

    XUSER_READSTATS_MSG msg;
    msg.dwTitleId = dwTitleId;
    msg.dwNumXuids = dwNumXuids;
    msg.pXuids = pXuids;
    msg.dwNumStatsSpecs = dwNumStatsSpecs;
    msg.pSpecs = pSpecs;
    msg.cbResults = cbResults;
    msg.pResults = pResults;
    if (XMsgStartIORequest(0xFB, 0x000B0021, pOverlapped, &msg, sizeof(msg)) < 0)
        return 0x65B;
    if (pOverlapped == 0)
        return GetLastError() != 0 ? 0x65B : 0;
    return 0x3E5;
}

// retail 827448D8
DWORD XUserCreateStatsEnumeratorByRank(DWORD dwTitleId, DWORD dwRankStart, DWORD dwNumRows, DWORD dwNumStatsSpecs,
                                       const XUSER_STATS_SPEC* pSpecs, DWORD* pcbBuffer, void** phEnum)
{
    DWORD dwError = XVerifySameFamily(dwTitleId);
    if (dwError != 0)
        return dwError;
    return XamUserCreateStatsEnumerator(dwTitleId, 1, dwRankStart, dwNumRows, dwNumStatsSpecs, pSpecs, pcbBuffer,
                                        phEnum);
}

// retail 82744938
DWORD XUserReadTileToTexture(DWORD dwTileType, DWORD dwTitleId, XUID qwItemId, DWORD dwUserIndex, void* pbTexture,
                             DWORD dwRowPitch, DWORD dwHeight, XOVERLAPPED* pOverlapped)
{
    DWORD dwError = XVerifySameFamily(dwTitleId);
    if (dwError != 0)
        return dwError;
    return XamUserReadTileToTexture(dwTileType, dwTitleId, qwItemId, dwUserIndex, pbTexture, dwRowPitch, dwHeight,
                                    pOverlapped);
}

// retail 82744AC8
DWORD XUserCreateAchievementEnumerator(DWORD dwTitleId, DWORD dwUserIndex, XUID xuid, DWORD dwDetailFlags,
                                       DWORD dwStartingIndex, DWORD cItem, DWORD* pcbBuffer, void** phEnum)
{
    DWORD dwError = XVerifySameFamily(dwTitleId);
    if (dwError != 0)
        return dwError;
    DWORD dwXuidKind = (DWORD)(xuid >> 48);
    if ((dwXuidKind & 0xF) == 9 && (dwXuidKind & 0xC0) != 0)
        return 0x57;
    return XamUserCreateAchievementEnumerator(dwTitleId, dwUserIndex, xuid, dwDetailFlags, dwStartingIndex, cItem,
                                              pcbBuffer, phEnum);
}

// retail 827449A0
DWORD XUserReadAchievementPicture(DWORD dwUserIndex, DWORD dwTitleId, DWORD dwPictureId, void* pbTexture, DWORD dwRowPitch,
                                  DWORD dwHeight, XOVERLAPPED* pOverlapped)
{
    return XUserReadTileToTexture(0, dwTitleId, (XUID)dwPictureId, dwUserIndex, pbTexture, dwRowPitch, dwHeight,
                                  pOverlapped);
}
}

extern "C"
{
DWORD XVerifySameFamily(DWORD dwTitleId); // retail 82746628
DWORD XamUserReadProfileSettings(DWORD dwTitleId, DWORD dwUserIndex, DWORD dwReserved1, DWORD dwReserved2,
    DWORD dwNumSettingIds, const DWORD* pdwSettingIds, DWORD* pcbResults, void* pResults,
    void* pOverlapped); // retail 82B67CE4 (xam import)
}

// retail 8292A898
extern "C" DWORD XUserReadProfileSettings(DWORD dwTitleId, DWORD dwUserIndex, DWORD dwNumSettingIds,
    const DWORD* pdwSettingIds, DWORD* pcbResults, void* pResults, void* pOverlapped)
{
    DWORD dwResult = XVerifySameFamily(dwTitleId);
    if (dwResult == 0)
        dwResult = XamUserReadProfileSettings(dwTitleId, dwUserIndex, 0, 0, dwNumSettingIds, pdwSettingIds,
            pcbResults, pResults, pOverlapped);
    return dwResult;
}

extern "C"
{
DWORD XamGetSystemVersion(void); // retail 82B67114 (xam import)
void* LoadLibraryA(const char* szName);
void* GetProcAddress(void* hModule, const char* szName);
int FreeLibrary(void* hModule);
DWORD XamParseGamerPictureKey(const void* pKey, DWORD* pdwTitleId, DWORD* pdwBigId,
    DWORD* pdwSmallId); // retail 82B67144, PROVISIONAL name
DWORD XamReadTile(DWORD dwType, DWORD dwTitleId, unsigned __int64 qwItemId, DWORD dwUserIndex, void* pbBuffer,
    DWORD dwPitch, DWORD dwHeight, void* pOverlapped); // retail 82B67134, PROVISIONAL name
}

typedef DWORD (*XAMREADTILEEX)(DWORD dwType, DWORD dwReserved1, DWORD dwReserved2, DWORD dwUserIndex, int bSmall,
    const void* pKey, void* pbBuffer, DWORD dwPitch, DWORD dwHeight, void* pOverlapped);

// retail 827449C0
extern "C" DWORD XUserReadGamerPictureByKey(const void* pKey, int bSmall, void* pbBuffer, DWORD dwPitch,
    DWORD dwHeight, void* pOverlapped)
{
    DWORD dwResult;
    void* hXam = 0;
    XAMREADTILEEX pfnReadTile;
    if (XamGetSystemVersion() >= 0x200A3F00 && (hXam = LoadLibraryA("xam.xex")) != 0 &&
        (pfnReadTile = (XAMREADTILEEX)GetProcAddress(hXam, (const char*)0x2FD)) != 0)
    {
        dwResult = pfnReadTile(0xC, 0, 0, 0xFE, bSmall, pKey, pbBuffer, dwPitch, dwHeight, pOverlapped);
    }
    else
    {
        DWORD dwTitleId;
        DWORD dwBigId;
        DWORD dwSmallId;
        dwResult = XamParseGamerPictureKey(pKey, &dwTitleId, &dwBigId, &dwSmallId);
        if (dwResult == 0)
        {
            DWORD dwItemId = bSmall ? dwSmallId : dwBigId;
            dwResult = XamReadTile(9, dwTitleId, dwItemId, 0xFE, pbBuffer, dwPitch, dwHeight, pOverlapped);
        }
    }
    if (hXam != 0)
        FreeLibrary(hXam);
    return dwResult;
}
