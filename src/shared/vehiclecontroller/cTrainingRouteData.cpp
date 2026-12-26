// z:\rtw\depts\prog\libraries\shared\vehiclecontroller\cTrainingRouteData.cpp
#include <string>
#include "fundamental/cString.h"
#include "fundamental/cFile.h"
#include "fundamental/cParser.h"

extern int g_n82C63D78;                        // retail 82C63D78: result code (open failed)
extern int g_n830D218C;                        // retail 830D218C: result code (saved)
extern float* sub_825931B8(void* pRoute, int nIndex); // retail 825931B8: route waypoint accessor (16-byte entries)

extern void sub_82599610(void* pRoute);                // retail 82599610: clears the route
extern void sub_8259C738(void* pRoute, float* pPoint);  // retail 8259C738: appends a waypoint (x, y, z)

// retail 82599A58 - PROVISIONAL name: reads D:\VehicleController\<name> (NumberWaypoints = n, then n "wpt = x, y, z" lines) into the route;
// result code goes to *pOut (g_n82C63D78 if the file cannot be opened, g_n830D218C otherwise)
int* sub_82599A58(int* pOut, void* pRoute, void* pFileName)
{
    sub_82599610(pRoute);
    const std::wstring& sName = *(const std::wstring*)pFileName;
    wchar_t szPath[0x80];
    Fun_Runtime::Fun_snwprintf(szPath, 0x80, L"D:\\VehicleController\\%s", sName.c_str());
    Fun_Runtime::cParser parser;
    if (!parser.Init(szPath))
    {
        *pOut = g_n82C63D78;
        return pOut;
    }
    int nCount = 0;
    parser.Have(L"NumberWaypoints");
    parser.Have(L"=");
    parser.HaveInt32(&nCount);
    float aPt[3];
    aPt[0] = 0.0f;
    aPt[1] = 0.0f;
    aPt[2] = 0.0f;
    for (unsigned int n = nCount; (int)n > 0 && n != 0; n--)
    {
        parser.Have(L"wpt");
        parser.Have(L"=");
        parser.HaveFloat(&aPt[0]);
        parser.Have(L",");
        parser.HaveFloat(&aPt[1]);
        parser.Have(L",");
        parser.HaveFloat(&aPt[2]);
        sub_8259C738(pRoute, aPt);
    }
    *pOut = g_n830D218C;
    return pOut;
}

// retail 82599CE0 - PROVISIONAL name: writes the route's waypoints to D:\VehicleController\<name>; result code goes to *pOut
void sub_82599CE0(int* pOut, void* pRoute, void* pFileName)
{
    const std::wstring& sName = *(const std::wstring*)pFileName;
    wchar_t szPath[0x80];
    Fun_Runtime::Fun_snwprintf(szPath, 0x80, L"D:\\VehicleController\\%s", sName.c_str());
    Fun_Runtime::cFile file;
    if (!file.OpenForWrite(szPath, 0x40000000))
    {
        *pOut = g_n82C63D78;
        return;
    }
    int nCount;
    if (*(int*)((char*)pRoute + 4) == 0)
        nCount = 0;
    else
        nCount = (*(int*)((char*)pRoute + 8) - *(int*)((char*)pRoute + 4)) >> 4;
    file.Printf("NumberWaypoints = %d\r\n", nCount);
    for (int i = 0; i < nCount; i++)
    {
        float* pWpt = sub_825931B8(pRoute, i);
        file.Printf("wpt = %f, %f, %f\r\n", (double)pWpt[0], (double)pWpt[1], (double)pWpt[2]);
    }
    *pOut = g_n830D218C;
}
