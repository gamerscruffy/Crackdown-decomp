// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/XUIFE_S_cScreenManager.cpp (raw-offset pass)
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
        char buf[0x1E0];
        sub_82692FC0(buf);
        *(void**)(buf + 0) = Glob_820E6C00;
        *(void**)(buf + 8) = Glob_820E6C10;
        sub_82628508(pThis, buf, 1);
        int hScene = *(int*)(buf + 4);
        if (hScene == 0)
        {
            Linear_82692B58((int)buf);
            return;
        }
        int hBack = XuiSceneGetBackScene(hScene);
        if (hBack != 0)
            sub_826E1318(*(int*)(buf + 4), hBack, 0xFD);
        Linear_82692B58((int)buf);
        nCount--;
    } while (nCount != 0);
}
