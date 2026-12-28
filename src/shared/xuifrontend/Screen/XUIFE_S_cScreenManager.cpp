// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/XUIFE_S_cScreenManager.cpp (raw-offset pass)
#include <string>
#include "fundamental/Memory.h"
extern void sub_82692FC0(void* pBuf);
extern void sub_82628508(void* pThis, void* pBuf, int a);
extern int XuiSceneGetBackScene(int hScene);
extern void sub_826E1318(int hObj, int hBack, int a);
extern int Linear_82692B58(int p0);
extern char Glob_820E6C00[]; // vtable
extern char Glob_820E6C10[]; // vtable

// retail 826282F8: PROVISIONAL name; pops nCount screens, re-parenting each new top scene's back scene
void XUIFE_S_cScreenManager_PopScreens_826282F8(void* pThis, int nCount)
{
    if (nCount == 0)
        return;
    do
    {
        char buf[0x1B0];
        sub_82692FC0(buf);
        *(void**)(buf + 0) = Glob_820E6C00;
        *(void**)(buf + 8) = Glob_820E6C10;
        sub_82628508(pThis, buf, 1);
        unsigned int hScene = *(int*)(buf + 4);
        if (hScene == 0)
        {
            Linear_82692B58((int)buf);
            return;
        }
        unsigned int hBack = XuiSceneGetBackScene(hScene);
        if (hBack != 0)
            sub_826E1318(*(int*)(buf + 4), hBack, 0xFD);
        Linear_82692B58((int)buf);
        nCount--;
    } while (nCount != 0);
}

// ---- Xui handle table (retail 82DE21BC): entries of 12 bytes { u16 gen; u16 flags; void* pObj; ... }, count at +8
extern char* g_p82DE21BC[3];
extern int g_n835AAB48;
extern int g_n835AAB5C;                   // retail 835AAB5C
extern char* XUIFE_SingletonInstance_82282BA0();
extern void sub_82692FC0(void* pBuf);
extern int Linear_82692B58(int p0);
extern char Glob_820E6C00[];
extern char Glob_820E6C10[];
extern int sub_826D94F8(int hScene, int a);
extern int sub_826D8B18(int a, void* pArg);
extern char sub_82629E08(void* pThis, void* pOut, void* pIn);
extern void sub_826E0FC8(int hObj);
extern void sub_8269BA10(void* p);
extern void sub_8269B3C8(void* pMsg, int nMsg);
extern int sub_826D9790(int hObj, void* pMsg);   // XuiSendMessage
extern void sub_826D73B0(char* pObj);            // Xui::_XuiDestroyObject
extern void XUIFE_S_cScreenManager_Navigate_82628918(char* pThis, int nScreen, int a, int bFlag, char* pReq);

// inlined Xui handle decode: returns the live object for a handle, or 0
static char* XUIFE_HandleToObj(int h)
{
    unsigned idx = h & 0xFFFF;
    if (idx >= *(unsigned*)((char*)g_p82DE21BC + 8))
        return 0;
    char* pEnt = g_p82DE21BC[0] + idx * 12;
    if ((*(unsigned short*)(pEnt + 2) & 1) != 1)
        return 0;
    if (*(unsigned short*)pEnt != (unsigned)h >> 16)
        return 0;
    return *(char**)(pEnt + 4);
}

// inlined Xui handle -> first word of the object's +0xC block (sub_826D99B0 inlined)
static int XUIFE_HandleToTarget(int h)
{
    char* pObj = XUIFE_HandleToObj(h);
    if (pObj == 0)
        return 0;
    return **(int**)(pObj + 0xC);
}

// inlined Xui destroy of the object a handle refers to: marks it +0x12|=1 and destroys it when its +0x10 count is 0
static void XUIFE_DestroyByHandle(int h)
{
    char* pObj = XUIFE_HandleToObj(h);
    if (pObj == 0)
        return;
    unsigned short nCount = *(unsigned short*)(pObj + 0x10);
    *(unsigned short*)(pObj + 0x12) |= 1;
    if (nCount == 0)
        sub_826D73B0(pObj);
}

// retail 82628628: PROVISIONAL name; destroys every scene in the singleton's scene chain that the manager no longer tracks
// (interrupting transitions via a message when needed), then navigates to nScreen
void XUIFE_S_cScreenManager_DestroyStaleScenes_82628628(char* pThis, int nScreen)
{
    char bufA[0x30];
    char msg[0x20];
    char bDone;
    do
    {
        bDone = 1;
        int hScene = *(int*)(XUIFE_SingletonInstance_82282BA0() + 8);
        char hList[0x1E0];
        sub_82692FC0(hList);
        *(void**)(hList + 0) = Glob_820E6C00;
        *(int*)(hList + 4) = 0;
        *(void**)(hList + 8) = Glob_820E6C10;
        char* pObj = 0;
        if (hScene != 0 && g_n835AAB48 != 0)
            pObj = (char*)sub_826D94F8(hScene, g_n835AAB48);
        if (pObj != 0)
        {
            char* pTmp = 0;
            if (sub_826D8B18((int)pObj, &pTmp) >= 0 && pTmp != 0)
            {
                int* p = *(int**)(pTmp + 0x18);
                *(int*)(hList + 4) = p ? XUIFE_HandleToTarget(*p) : 0;
            }
            while (*(int*)(hList + 4) != 0)
            {
                char bMatched = sub_82629E08(pThis, bufA, hList);
                int hCur = *(int*)(hList + 4);
                if (bMatched & 0xFF)
                {
                    *(int*)(hList + 4) = 0;
                    if (hCur == 0 || g_n835AAB48 == 0)
                        break;
                    char* pO = (char*)sub_826D94F8(hCur, g_n835AAB48);
                    if (pO == 0)
                        break;
                    char* pT = 0;
                    if (sub_826D8B18((int)pO, &pT) < 0 || pT == 0)
                        continue;
                    int* p2 = *(int**)(pT + 0x20);
                    *(int*)(hList + 4) = p2 ? XUIFE_HandleToTarget(*p2) : 0;
                    continue;
                }
                bDone = 0;
                int bAbort = 0;
                if (hCur != 0 && g_n835AAB5C != 0)
                {
                    char* pO = (char*)sub_826D94F8(hCur, g_n835AAB5C);
                    if (pO != 0)
                    {
                        char* pT = 0;
                        if (sub_826D8B18((int)pO, &pT) >= 0 && pT != 0 && (*(unsigned*)(pT + 0x38) & 3) != 0)
                        {
                            sub_826E0FC8(*(int*)(hList + 4));
                            bAbort = 1;
                        }
                    }
                }
                if (!bAbort)
                {
                    sub_8269BA10(hList + 4);
                    int hMsgTarget = *(int*)(hList + 4);
                    sub_8269B3C8(msg, 0xA);
                    if (sub_826D9790(XUIFE_HandleToTarget(hMsgTarget), msg) >= 0)
                        XUIFE_DestroyByHandle(XUIFE_HandleToTarget(hMsgTarget));
                }
                break;
            }
        }
        Linear_82692B58((int)hList);
    } while (!bDone);
    XUIFE_S_cScreenManager_Navigate_82628918(pThis, nScreen, 0, 1, 0);
}

extern int g_n82D94DD8;               // retail 82D94DD8
extern int g_n82C436DC;               // retail 82C436DC
extern int g_n835AAB5C;               // retail 835AAB5C
extern char g_b82DE3F9A;              // retail 82DE3F9A
extern int g_n82DE0E94;               // retail 82DE0E94
extern char g_Glob82C6324C[];         // retail 82C6324C (lock object)
extern int* sub_8240E880();
extern void sub_827437A8(int a, void* pOut);
extern void sub_82629380(void* pOut, char* pThis, int nScreen);
extern int sub_826D94F8(int hScene, int a);
extern void sub_8253E2D8(void* pLock);
extern void sub_8253E350(void* pLock);
extern char sub_82629EF8(int nScreen);
extern std::wstring* sub_82620FC0(void* pOut, std::wstring* pIn);   // Fun_Runtime::cString::cString
extern int sub_826E0BE8(const wchar_t* pFind, const wchar_t* pStr, int a, void* pOut);
extern void sub_826E10B0(int hScene, int a, int b, int c);
extern void sub_826E0E80(int hObj, int a, int b);
extern char* XUIFE_SingletonInstance_82282BA0();
extern void sub_8262A198(char* pThis, std::wstring sPath);
extern wchar_t Glob_820C9F40[];
extern void* g_p82DE44B0;

// retail 82628918: PROVISIONAL name; navigates to screen nScreen: records it at +0x34, builds its scene path, and when the path has
// no "://" prefix navigates the existing scene (pReq+4) or the singleton's scene to it
void XUIFE_S_cScreenManager_Navigate_82628918(char* pThis, int nScreen, int a, int bFlag, char* pReq)
{
    short aTime[2];
    char aPath[0x20];
    char aScene[0x1E0];
    char aName[0x20];
    char aCopy[0x20];
    if (g_n82D94DD8 != 0 && sub_8240E880() != 0)
    {
        int* pObj = sub_8240E880();
        int nVal = (*(int (**)(void*))(*pObj + 0x40))(pObj);
        aTime[0] = 0;
        aTime[1] = 0;
        sub_827437A8(nVal, aTime);
        g_n82C436DC = 0;
    }
    *(int*)(pThis + 0x34) = nScreen;
    sub_82629380(aPath, pThis, nScreen);
    sub_82692FC0(aScene);
    *(void**)(aScene + 0) = Glob_820E6C00;
    *(void**)(aScene + 8) = Glob_820E6C10;
    int hScene;
    if (pReq == 0)
    {
        sub_82628508(pThis, aScene, 0);
        hScene = *(int*)(aScene + 4);
    }
    else
    {
        hScene = *(int*)(pReq + 4);
        *(int*)(aScene + 4) = hScene;
    }
    if (hScene != 0 && g_n835AAB5C != 0)
    {
        int nRes = sub_826D94F8(hScene, g_n835AAB5C);
        if (nRes != 0)
            sub_826D8B18(nRes, aTime);
    }
    sub_8253E2D8(g_Glob82C6324C);
    std::wstring sName;
    sName.assign(*(std::wstring*)aPath, 0, std::wstring::npos);
    if (g_b82DE3F9A == 0)
    {
        if (sub_82629EF8(nScreen) != 0)
        {
            std::wstring* pStr = sub_82620FC0(aCopy, &sName);
            sub_8262A198(pThis, *pStr);
        }
        else
            g_p82DE44B0 = (void*)g_n82DE0E94;
    }
    int nOut = 0;
    if (sub_826E0BE8(Glob_820C9F40, sName.c_str(), 0, &nOut) == 0)
    {
        if (*(int*)(aScene + 4) != 0 && (bFlag & 0xFF) == 0)
            sub_826E10B0(*(int*)(aScene + 4), 0, nOut, 0xFD);
        else
            sub_826E0E80(*(int*)(XUIFE_SingletonInstance_82282BA0() + 8), nOut, 0xFD);
        sub_8253E350(g_Glob82C6324C);
    }
    Linear_82692B58((int)aScene);
}

// retail 826299E0: PROVISIONAL name; finds the tracked screen whose object+8 equals nScreen in the +0x3C vector and destroys its
// scene (via a message when its transitions are still active), repeating until none is left
void XUIFE_S_cScreenManager_DestroyScreen_826299E0(char* pThis, int nScreen)
{
    char msg[0x40];
    char bDone;
    do
    {
        bDone = 1;
        char* pEnd = *(char**)(pThis + 0x40);
        char* pIt = *(char**)(pThis + 0x3C);
        for (; pIt != pEnd; pIt += 8)
        {
            if (*(int*)(*(char**)(pIt + 4) + 8) != nScreen)
                continue;
            bDone = 0;
            char* pInner = *(char**)(*(char**)(pIt + 4) + 0xC);
            int hScene = *(int*)(pInner + 4);
            if (hScene != 0 && g_n835AAB5C != 0)
            {
                char* pO = (char*)sub_826D94F8(hScene, g_n835AAB5C);
                if (pO != 0)
                {
                    char* pT = 0;
                    if (sub_826D8B18((int)pO, &pT) >= 0 && pT != 0 && (*(unsigned*)(pT + 0x38) & 3) != 0)
                    {
                        sub_826E0FC8(*(int*)(*(char**)(*(char**)(pIt + 4) + 0xC) + 4));
                        break;
                    }
                }
            }
            sub_8269BA10(pInner + 4);
            int hMsg = *(int*)(*(char**)(*(char**)(pIt + 4) + 0xC) + 4);
            sub_8269B3C8(msg, 0xA);
            if (sub_826D9790(XUIFE_HandleToTarget(hMsg), msg) >= 0)
                XUIFE_DestroyByHandle(XUIFE_HandleToTarget(hMsg));
            break;
        }
    } while (!bDone);
}

// retail 8262A098: replaces the last 3 characters of the path (its extension) with L"xzp"
std::wstring sub_8262A098(std::wstring sPath)
{
    std::wstring sResult;
    sResult.assign(sPath.begin(), sPath.end() - 3);
    sResult.append(std::wstring(L"xzp"), 0, std::wstring::npos);
    return sResult;
}

extern void* sub_826212C0(void* pMem, std::wstring& sPath);
extern void sub_82621560(void* pThis, std::wstring& sPath);
extern void* g_p82DE44B0;    // retail 82DE44B0, current scene loader

// retail 8262A198: PROVISIONAL name; points the 0xC8-byte scene loader at the resolved path, creating it on first use
void XUIFE_S_cScreenManager_SetPath_8262A198(char* pThis, std::wstring sPath)
{
    std::wstring sCopy;
    sCopy.assign(sPath, 0, std::wstring::npos);
    std::wstring sResolved = sub_8262A098(sCopy);
    if (*(void**)(pThis + 0x48) == 0)
    {
        void* pLoader = 0;
        char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/XUIFE_S_cScreenManager.cpp", 0x393) char[0xC8];
        if (pMem != 0)
            pLoader = sub_826212C0(pMem, sResolved);
        *(void**)(pThis + 0x48) = pLoader;
    }
    else
    {
        sub_82621560(*(void**)(pThis + 0x48), sResolved);
    }
    g_p82DE44B0 = *(void**)(pThis + 0x48);
}
