// z:\rtw\depts\prog\libraries\shared\fundamental\Fundamental.h (Fundamental.cpp is a real source file;
// the 2007 Release build asserts "Fundamental library already initialised!" in cFundamental::Init there)
// The fundamental library's global state: project name/version, build type, platform, run number and
// the working/output directories. Names are Burn's (Fun_Runtime::cFundamental, G_Fundamental and the free
// Ret* accessors). Retail's layout is Burn's without the DLC tables (+0x108..+0x234), so 0x108 bytes.
#ifndef FUNDAMENTAL_H
#define FUNDAMENTAL_H

#include "cString.h"

namespace Fun_Runtime
{

class cFundamental
{
public:
    cFundamental();                              // retail 82376A50 (static init 82B1F3C8, atexit 82B5B0F8)
    __forceinline ~cFundamental() {}             // inlined into retail atexit 82B5B0F8 (plain inline is not)

    // retail 82376B20 (1 caller: Fun_Runtime::Init 82377278). Creates the working, output and log
    // directories if missing, then reads the run number and Version.txt. bUnused is never read.
    void Init(const wchar_t* pWorkingDir, const wchar_t* pOutputDir, const wchar_t* pLogOutputDir,
              const wchar_t* pDataOutputDir, bool bUnused);

    bool IsInitialised() const { return m_bInitialised; }
    const cString& RetPlatformName() const { return m_sPlatformName; }
    const cString& RetBuildType() const { return m_sBuildType; }
    const cString& RetProjectName() const { return m_sProjectName; }
    const int RetIntVersionNumber() const { return m_nVersionNumber; }
    int RetRunNum() const { return m_nRunNum; }
    const cString& RetVersionNumber() const { return m_sVersionNumber; }
    const cString& RetWorkingDir() const { return m_WorkingDir; }
    const cString& RetOutputDir() const { return m_OutputDir; }
    const cString& RetLogOutputDir() const { return m_LogOutputDir; }
    const cString& RetDataOutputDir() const { return m_DataOutputDir; }
    const cString& RetExeDir() const { return m_ExeDir; }

private:
    void CalcRunNum();                           // retail 82376DB0
    void ReadNameAndVersionNumber();             // retail 82376850

    // Inlined into ReadNameAndVersionNumber: a checksum of the version text (low 7 bits of each character
    // summed), not a parsed number.
    unsigned int GetVersionFromString(const cString& sVersion)
    {
        unsigned int nVersion = 0;
        for (cString::const_iterator it = sVersion.begin(); it != sVersion.end(); ++it)
            nVersion += *it & 0x7f;
        return nVersion;
    }

    bool m_bInitialised;                         // +0x00
    int m_nRunNum;                               // +0x04
    unsigned int m_nVersionNumber;               // +0x08
    cString m_sVersionNumber;                    // +0x0c
    cString m_sProjectName;                      // +0x28
    cString m_sBuildType;                        // +0x44
    cString m_sPlatformName;                     // +0x60
    cString m_WorkingDir;                        // +0x7c
    cString m_OutputDir;                         // +0x98
    cString m_LogOutputDir;                      // +0xb4
    cString m_DataOutputDir;                     // +0xd0
    cString m_ExeDir;                            // +0xec
};

extern cFundamental G_Fundamental;               // retail 8306F348

inline bool IsFundamentalInitialised() { return G_Fundamental.IsInitialised(); }
inline const cString& RetPlatformName() { return G_Fundamental.RetPlatformName(); }
inline const cString& RetBuildType() { return G_Fundamental.RetBuildType(); }
inline const cString& RetProjectName() { return G_Fundamental.RetProjectName(); }
inline int RetRunNum() { return G_Fundamental.RetRunNum(); }
inline const cString& RetVersionNumber() { return G_Fundamental.RetVersionNumber(); }
inline const cString& RetWorkingDir() { return G_Fundamental.RetWorkingDir(); }
inline const cString& RetOutputDir() { return G_Fundamental.RetOutputDir(); }
inline const cString& RetLogOutputDir() { return G_Fundamental.RetLogOutputDir(); }
inline const cString& RetDataOutputDir() { return G_Fundamental.RetDataOutputDir(); }
inline const cString& RetExeDir() { return G_Fundamental.RetExeDir(); }

// <output>LogFiles\<prefix>_<run number, 4 digits>.<ext>. retail 82376E90 (7 callers: spew, network log,
// replays, resource cache, script profile)
cString BuildLogfileName(const cString& sPrefix, const cString& sExtension);

// Deletes <output>LogFiles\<prefix>*<ext> files whose run number is 20 or more runs old.
// retail 82376FD0 (3 callers: Fun_Runtime::Init, replay setup)
void CleanUpLogFiles(const cString& sPrefix, const cString& sExtension);

// The fundamental library's entry point (Burn: FundamentalInit(bool, const wchar_t*, const wchar_t*)).
// retail 82377278, called once from Core.cpp (823225C0) as FundamentalInit(true, L"D:\\", L""). LTCG
// propagated those constants into the body, so retail's copy ignores r3-r5 and loads the strings itself.
void FundamentalInit(bool bUnused, const wchar_t* pWorkingDir, const wchar_t* pOutputDir);

} // namespace Fun_Runtime

#endif // FUNDAMENTAL_H
