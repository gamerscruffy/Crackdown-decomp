// GDb console output (z:\rtw\depts\prog\libraries\shared\graphicaldebug). Name and signature from the Crackdown 2
// decomp (GDb::ConsoleOutput, RuffKing/Burn PDBs).
#ifndef GRAPHICALDEBUG_CONSOLE_H
#define GRAPHICALDEBUG_CONSOLE_H

namespace GDb
{
    // retail 82321510. PROVISIONAL name/signature: the shared sink every console output path calls
    // (callers pass 0, the text, true, false).
    void CommonConsoleOutput(int nChannel, const wchar_t* pText, bool bNewLine, bool bHighlight);

    // retail 823216B0: formats into a 255-character buffer and hands it to CommonConsoleOutput.
    void ConsoleOutput(const wchar_t* fmt, ...);

    // retail 82321630 (defined in cDebugConsoleCommands3.cpp): narrow-string console output.
    void ConsoleOutputA(const char* pText);
    void ConsoleOutputChannel(int nChannel, const wchar_t* fmt, ...); // PROVISIONAL name
}

#endif // GRAPHICALDEBUG_CONSOLE_H
