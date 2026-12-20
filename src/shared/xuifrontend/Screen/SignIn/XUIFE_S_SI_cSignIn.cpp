// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/SignIn/XUIFE_S_SI_cSignIn.cpp (raw-offset pass)
extern unsigned char g_b82DE44F0;
extern unsigned char g_b82DE44F3;
extern void sub_82460250();
extern void sub_82619560();
extern void* XUIFE_SingletonInstance_8268D880();
extern void sub_8266CB90(void* pThis);
extern void sub_82325970();
extern int LinearHelper_82743800(int, int); // retail 82743800

// retail 8266EA70: PROVISIONAL name; leave the sign-in screen: normally return to state 5, otherwise relaunch the title
void XUIFE_S_SI_cSignIn_Finish_8266EA70(char* pThis)
{
    if (g_b82DE44F0 == 0)
    {
        sub_82460250();
        sub_82619560();
        void* pMgr = XUIFE_SingletonInstance_8268D880();
        sub_8266CB90(pMgr);
        *(int*)(pThis + 0xC) = 5;
        return;
    }
    g_b82DE44F3 = 1;
    sub_82325970();
    LinearHelper_82743800((int)"d:\\default.xex", 0);
}
