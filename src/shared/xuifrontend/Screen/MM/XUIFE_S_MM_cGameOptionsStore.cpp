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

extern char Vtbl_820E6234[]; // retail 820E6234
extern char Vtbl_820ACA58[]; // retail 820ACA58
extern char Vtbl_820ACA54[]; // retail 820ACA54
extern char Vtbl_820E5958[]; // retail 820E5958
extern int sub_82418938(); // retail 82418938
extern int g_n82DE44E4; // retail 82DE44E4

// retail 8265DC68 (PROVISIONAL name): constructor. The +0x10 sub-object has a virtual base whose vtable pointer is fixed up through its vbtable.
char* cGameOptionsStore_Construct_8265DC68(char* pThis)
{
    char* pSub = pThis + 0x10;
    *(char**)pThis = Vtbl_820E6234;
    *(char**)pSub = Vtbl_820ACA58;
    *(int*)(pSub + 0xD0) = 0;
    *(char**)(pSub + 0xCC) = Vtbl_820E5958;
    *(char**)(pSub + *(int*)(*(int*)pSub + 4)) = Vtbl_820ACA54;
    *(unsigned char*)(pThis + 0x8) = 0;
    sub_823C65A0();
    if (sub_82418938() == 2)
        *(int*)(pThis + 0xF8) = 1;
    else
        *(int*)(pThis + 0xF8) = 0;
    *(int*)(pThis + 0xE4) = 0;
    *(int*)(pThis + 0xF0) = g_n82DE44E4;
    ((cGameOptionsStore*)pThis)->Reset();
    return pThis;
}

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

// retail 8265DD88 (PROVISIONAL name): keeps the XL preference's character-model id (+0x624+0xA0) valid; if no
// sCharacterModel (stride 0x40, id at +0, flag byte at +0x3C) has that id with the flag set, falls back to the first model's id.
// RetCharacterModels returns std::vector<sCharacterModel>& (proxy at +0, begin +4, end +8); declared raw here.
extern char* RetCharacterModels(); // retail: gamemanager/cGameManager.cpp
void sub_8265DD88()
{
    char* pPref = XL_SingletonInstance_821FA3D8() + 0x624;
    char* pIt = *(char**)(RetCharacterModels() + 4);
    while (pIt != *(char**)(RetCharacterModels() + 8))
    {
        if (*(int*)pIt == *(int*)(pPref + 0xA0) && *(unsigned char*)(pIt + 0x3C) != 0)
            return;
        pIt += 0x40;
    }
    pIt = *(char**)(RetCharacterModels() + 4);
    *(int*)(pPref + 0xA0) = *(int*)pIt;
}

// retail 82434A70 (PROVISIONAL name; vtable 820ACA58 slot 19): tags the value descriptor as type 1 and copies the int at this-4.
void XUIFE_S_MM_cGameOptionsStore_Slot19_82434A70(char* pThis, char* pOut)
{
    pOut[0] = 1;
    *(int*)(pOut + 8) = *(int*)(pThis - 4);
}

// retail 82434B70 (PROVISIONAL name; vtable 820ACA58 slot 24): tags the value descriptor as type 2 and copies the 64-bit value at this-8.
void XUIFE_S_MM_cGameOptionsStore_Slot24_82434B70(char* pThis, char* pOut)
{
    pOut[0] = 2;
    *(__int64*)(pOut + 8) = *(__int64*)(pThis - 8);
}

// ---- adjustor thunks in secondary vtables (PROVISIONAL names): adjust this, tail-call ----
extern void sub_82434A70(void* pThis);

// retail 8245D708
void XUIFE_S_MM_cGameOptionsStore_Thunk_8245D708(char* pThis)
{
    sub_82434A70(pThis - 4);
}
