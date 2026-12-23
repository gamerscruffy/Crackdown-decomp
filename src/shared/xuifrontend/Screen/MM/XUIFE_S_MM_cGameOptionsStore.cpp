// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen\MM\XUIFE_S_MM_cGameOptionsStore.cpp (part)
// The class layout is only modeled as far as the functions below need (PROVISIONAL names).

extern char* XL_SingletonInstance_821FA3D8();
extern int Preference_QueueWrite_82419108(char* pPreferences); // retail 82419108 (XL_cPreference.cpp, declared only)
extern void sub_823C65A0(); // retail 823C65A0: Live::cSingleton<...>::Instance (template argument unknown)

class cGameOptionsStore
{
public:
    virtual void Refresh() = 0; // vtable +0 (PROVISIONAL name): re-reads the options after a change

    void Reset();                        // retail 8265DD20 PROVISIONAL name
    void SetUnknownF4(int nValue);       // retail 8265DF20 PROVISIONAL name: also stored into the XL preferences
    void SetPreference88C(int nValue);   // retail 8265E038 PROVISIONAL name
    void SetPreference894(int nValue);   // retail 8265E130 PROVISIONAL name
    void SetConnection(int nConnection); // retail 8265DE50 PROVISIONAL name (asserts compare with eConnection_Lan)

    unsigned char m_Unknown04[0xE8 - 0x04];
    int m_nUnknownE8;  // +0xE8
    int m_nUnknownEC;  // +0xEC
    unsigned char m_Unknown0F0[4];
    int m_nUnknownF4;  // +0xF4 PROVISIONAL name
    int m_nConnection; // +0xF8 PROVISIONAL name
    bool m_bUnknownFC; // +0xFC
};

// retail 8265DD20
void cGameOptionsStore::Reset()
{
    m_nUnknownE8 = 0;
    m_nUnknownEC = 0;
    int nValue = *(int*)(XL_SingletonInstance_821FA3D8() + 0x884);
    m_bUnknownFC = false;
    m_nUnknownF4 = nValue;
    Refresh();
}

// retail 8265DF20
void cGameOptionsStore::SetUnknownF4(int nValue)
{
    char* pPreferences = XL_SingletonInstance_821FA3D8() + 0x624;
    *(int*)(pPreferences + 0x260) = nValue;
    Preference_QueueWrite_82419108(pPreferences);
    if (m_nUnknownF4 != nValue)
    {
        m_nUnknownF4 = nValue;
        Refresh();
    }
}

// retail 8265DE50
void cGameOptionsStore::SetConnection(int nConnection)
{
    if (m_nConnection != nConnection)
    {
        sub_823C65A0();
        m_nConnection = nConnection;
        Refresh();
    }
}

// retail 8265E038: writes XL preference +0x88C (and notifies) only when it changes
void cGameOptionsStore::SetPreference88C(int nValue)
{
    if (*(int*)(XL_SingletonInstance_821FA3D8() + 0x88C) != nValue)
    {
        char* pPreferences = XL_SingletonInstance_821FA3D8() + 0x624;
        *(int*)(pPreferences + 0x268) = nValue;
        Preference_QueueWrite_82419108(pPreferences);
        Refresh();
    }
}

// retail 8265E130
void cGameOptionsStore::SetPreference894(int nValue)
{
    if (*(int*)(XL_SingletonInstance_821FA3D8() + 0x894) != nValue)
    {
        char* pPreferences = XL_SingletonInstance_821FA3D8() + 0x624;
        *(int*)(pPreferences + 0x270) = nValue;
        Preference_QueueWrite_82419108(pPreferences);
        Refresh();
    }
}
