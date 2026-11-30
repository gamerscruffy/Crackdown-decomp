// z:\rtw\depts\prog\libraries\shared\fundamental\Fundamental.cpp
// Retail 82376850..823776EC: cFundamental (constructor, Init, run number, Version.txt), the log file
// helpers BuildLogfileName / CleanUpLogFiles and the library entry point FundamentalInit (82377278; the
// 2007 Release build's copy at 82D3C508 asserts in Fundamental.cpp). Names are Burn's. cSpew.cpp follows.
//
// The 2007 Release build's versions also EMIT "RunNum = %d" (CalcRunNum) and "Fundamental object
// initialised" (Init), and Init asserts "Fundamental library already initialised!"; Final compiles all of
// these out.
#include "Fundamental.h"
#include "cFile.h"
#include "cParser.h"
#include "cStringStream.h"
#include "cSpew.h"
#include "cThread.h"
#include "Timers.h"
#include <iomanip>
#include <wchar.h>
#include <stdlib.h>

namespace Fun_Runtime
{

cFundamental G_Fundamental; // retail 8306F348

// retail 82376A50. m_nVersionNumber is left uninitialised.
cFundamental::cFundamental()
{
    m_bInitialised = false;
    m_nRunNum = 0;
}

// retail 82376850. Version.txt in the working directory holds two quoted strings: the project name, then
// the version.
void cFundamental::ReadNameAndVersionNumber()
{
    cString fileName = m_WorkingDir + L"Version.txt";
    cParser parser;
    if (!parser.Init(fileName.c_str()))
    {
        m_sVersionNumber = L"N/A";
        m_sProjectName = L"Unnamed Project";
    }
    else
    {
        wchar_t buffer[0x80];
        parser.MustBeString(buffer, 0x80); // retail 8237D3D0
        m_sProjectName = buffer;
        parser.MustBeString(buffer, 0x80); // retail 8237D3D0
        m_sVersionNumber = buffer;
    }
    m_nVersionNumber = GetVersionFromString(m_sVersionNumber);
}

// retail 82376B20
void cFundamental::Init(const wchar_t* pWorkingDir, const wchar_t* pOutputDir, const wchar_t* pLogOutputDir,
                        const wchar_t* pDataOutputDir, bool bUnused)
{
    ASSERT(!m_bInitialised); // "Fundamental library already initialised!" (Release/Test only)

    cString exeDir;
    cFile::GetExeDir(exeDir);
    m_ExeDir = exeDir;

    if (!cFile::DoesFileExist(pWorkingDir))
        cFile::CreateDirTree(pWorkingDir);
    if (!cFile::DoesFileExist(pOutputDir))
        cFile::CreateDirTree(pOutputDir);

    // The log directory goes through a cString first; the directory is still created from c_str()
    // through a second temporary.
    cString logOutputDir(pLogOutputDir);
    if (!cFile::DoesFileExist(logOutputDir.c_str()))
        cFile::CreateDirTree(logOutputDir.c_str());

    m_WorkingDir = pWorkingDir;
    m_OutputDir = pOutputDir;
    m_LogOutputDir = pLogOutputDir;
    m_DataOutputDir = pDataOutputDir;

    CalcRunNum();
    ReadNameAndVersionNumber();

    m_sBuildType = L"Final";
    m_sPlatformName = L"Xenon";
    m_bInitialised = true;
}

// retail 82376DB0. The run number lives in <output>LogFiles\RunNum.txt; 1 if the file is missing. If the
// file exists but holds no number, m_nRunNum keeps its previous value.
void cFundamental::CalcRunNum()
{
    cString fileName = m_OutputDir + L"LogFiles\\RunNum.txt";
    cParser parser;
    if (!parser.Init(fileName.c_str()))
        m_nRunNum = 1;
    else
        parser.HaveInt32(&m_nRunNum);
}

// retail 82376E90. The width is reset to 0 after the run number, so the extension is written unpadded.
cString BuildLogfileName(const cString& sPrefix, const cString& sExtension)
{
    cWStringStream1024 fileName;
    fileName << (RetOutputDir() + L"LogFiles\\") << sPrefix << L'_' << std::setw(4) << std::setfill(L'0')
             << RetRunNum() << std::setw(0) << sExtension;
    return cString(fileName.RetString());
}

// retail 82376FD0. The run number is whatever follows the first '_' in the file name.
// ORIGINAL BUG: a prefix that itself contains '_' makes every match parse as run 0, so once the current
// run number reaches 20 those logs are deleted even when they are new.
void CleanUpLogFiles(const cString& sPrefix, const cString& sExtension)
{
    cWStringStream1024 searchPath;
    searchPath << (RetOutputDir() + L"LogFiles\\") << sPrefix << L"_*" << sExtension;

    cString fileName;
    WIN32_FIND_DATAA findData;
    HANDLE hFind = cFile::FindFirstFile(searchPath.RetString(), &findData);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            fileName = cString(findData.cFileName);
            const wchar_t* pUnderscore = wcschr(fileName.c_str(), L'_'); // retail 82AB9D58
            if (pUnderscore != 0 && (pUnderscore - fileName.c_str()) < (int)wcslen(fileName.c_str()))
            {
                int nRunNum = _wtoi(pUnderscore + 1); // retail 82AB61E0 (wcstol(p, 0, 10))
                cWStringStream1024 filePath;
                filePath << (RetOutputDir() + L"LogFiles\\") << fileName.c_str();
                if (nRunNum <= RetRunNum() - 20)
                    cFile::DelTree(cString(filePath.RetString()));
            }
        } while (FindNextFileA(hFind, &findData)); // retail 827434A8
        FindClose(hFind);                          // retail 82742480
    }
}

// retail 82377278. Directory names: the log and data directories are <output>LogFiles\ and
// <output>DataFiles\ (no slash is added to pOutputDir first; it is L"" in retail), the output and working
// directories get a trailing slash. Then: memory already in use is charged to eMem_Init, the main thread is
// registered as "MainLoop", cFundamental is initialised, Spew_<run>.txt is opened as the spew log, old Spew
// and Screenshot files are deleted, SpewInclusions.txt is loaded and the performance counter is read.
// The thread handle is duplicated with access 0 and options 0 (not DUPLICATE_SAME_ACCESS).
void FundamentalInit(bool bUnused, const wchar_t* pWorkingDir, const wchar_t* pOutputDir)
{
    cString logOutputDir(pOutputDir);
    logOutputDir += L"LogFiles\\";
    cString dataOutputDir(pOutputDir);
    dataOutputDir += L"DataFiles\\";

    cAllocationTypeSize::Instance().RecordInitialMemory();

    cString outputDir;
    outputDir = cString(pOutputDir);
    outputDir.AppendDirSlash();
    cString workingDir;
    workingDir = cString(pWorkingDir);
    workingDir.AppendDirSlash();

    HANDLE hThread;
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &hThread, 0, FALSE, 0); // retail 82743A40
    cThreadManager::SetupSystemThreadId();
    cThreadManager::AddSystemThread(L"MainLoop", hThread);

    G_Fundamental.Init(workingDir.c_str(), outputDir.c_str(), logOutputDir.c_str(), dataOutputDir.c_str(), bUnused);

    cString spewFileName = BuildLogfileName(cString(L"Spew"), cString(L".txt"));
    CleanUpLogFiles(cString(L"Spew"), cString(L".txt"));
    CleanUpLogFiles(cString(L"Screenshot"), cString(L".bmp"));
    G_Spew.SetupLogFile(spewFileName.c_str()); // std::wstring temporary (8231D5C0)

    cString inclusionsFileName(workingDir);
    inclusionsFileName += L"SpewInclusions.txt";
    G_Spew.LoadInclusions(inclusionsFileName.c_str());

    cTimer::Init();
}

} // namespace Fun_Runtime
