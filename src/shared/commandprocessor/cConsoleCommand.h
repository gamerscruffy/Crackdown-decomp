// z:\rtw\depts\prog\libraries\shared\commandprocessor\cConsoleCommand.h (path from source_paths.txt; Burn: Cmd::cConsoleCommand, size 0x20,
// the same layout in CD1). A debug console command: a static object whose constructor registers it with the command processor.
#ifndef CCONSOLECOMMAND_H
#define CCONSOLECOMMAND_H

namespace Cmd
{

typedef void (*tConsoleCommandFn)(void* pObject, wchar_t* pArgs); // Burn types it void (**)(void*, wchar_t*)
typedef void (*tConsoleCommandExFn)(void* pObject, wchar_t* pArgs, void* pPlayer, int nUnknown, int eFromDevice, int eToDevice); // PROVISIONAL: PLAYER::cPlayer*, eCommandDevice

class cConsoleCommand
{
public:
    // Inlined default constructor (retail 823921D8 zeroes all fields of the embedded command, byte +0x1D included).
    cConsoleCommand()
        : m_sName(0), m_pCommand(0), m_pObject(0), m_sHelp(0), m_sCategory(0), m_pNext(0), m_pCommandEx(0), m_bSync(false) {}
    ~cConsoleCommand(); // Burn: RemoveFromConsole; retail inlines it (82392448: if the command processor exists, RemoveCommand(this))

    // Burn's constructor with the registration arguments: forwards to Add.
    cConsoleCommand(const wchar_t* sName, tConsoleCommandFn pCommand, void* pObject, const wchar_t* sHelp,
                    const wchar_t* sCategory, bool bSync, tConsoleCommandExFn pCommandEx)
    {
        Add(sName, pCommand, pObject, sHelp, sCategory, bSync, pCommandEx);
    }

    // retail 82321728 (42 callers: the registration of every console command). Inlines AddToConsole. Burn's name: it
    // returns nothing (not a constructor), and cMovableLight's constructor zeroes its command members (the default
    // constructor) before calling it on them.
    void Add(const wchar_t* sName, tConsoleCommandFn pCommand, void* pObject, const wchar_t* sHelp,
             const wchar_t* sCategory, bool bSync, tConsoleCommandExFn pCommandEx);

    const wchar_t* m_sName;          // +0x00
    tConsoleCommandFn m_pCommand;    // +0x04
    void* m_pObject;                 // +0x08
    const wchar_t* m_sHelp;          // +0x0C
    const wchar_t* m_sCategory;      // +0x10
    cConsoleCommand* m_pNext;        // +0x14
    tConsoleCommandExFn m_pCommandEx; // +0x18
    unsigned char m_nCatIndex;       // +0x1C
    bool m_bSync;                    // +0x1D
};

} // namespace Cmd

#endif // CCONSOLECOMMAND_H
