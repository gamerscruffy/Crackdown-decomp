// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/SaveGame/XUIFE_S_SG_cSave.cpp (raw-offset pass)
#include "savegame/xenon/SG_X_cDeviceIO.h"

extern char* sub_823508F8();
extern void sub_826299E0(void* pObj, int a);
extern void* XUIFE_SingletonInstance_826906E0();
extern void XUIFE_S_cScreenManager_PopScreens_826282F8(void* pThis, int nCount);
extern void sub_82672DD8(void* pThis, int nState);

// retail 826731D0: PROVISIONAL name; finish the save-game screen: pop the screen when the current one is 0x15
// (for the states that do so), mark the device IO flag and continue with the state held by the singleton
void XUIFE_S_SG_cSave_Finish_826731D0(char* pThis)
{
    *(unsigned char*)(pThis + 4) = 0;
    void* pObj = sub_823508F8();
    sub_826299E0(pObj, 5);
    char* pState = (char*)XUIFE_SingletonInstance_826906E0();
    switch (*(unsigned int*)(pState + 4))
    {
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    {
        char* pMgr = sub_823508F8();
        if (*(int*)(*(int*)(*(int*)(pMgr + 0x2C) - 4) + 0x80) == 0x15)
            XUIFE_S_cScreenManager_PopScreens_826282F8(sub_823508F8(), 1);
        break;
    }
    default:
        break;
    }
    SaveGame::cDeviceIO::RetInstance()->m_bFlag06 = true;
    char* pState2 = (char*)XUIFE_SingletonInstance_826906E0();
    sub_82672DD8(pThis, *(int*)(pState2 + 4));
}
