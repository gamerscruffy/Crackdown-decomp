// z:\rtw\depts\prog\libraries\shared\vehiclecontroller\cTrainingRouteData.cpp
#include <string>
#include "fundamental/cString.h"
#include "fundamental/cFile.h"

extern int g_n82C63D78;                        // retail 82C63D78: result code (open failed)
extern int g_n830D218C;                        // retail 830D218C: result code (saved)
extern float* sub_825931B8(void* pRoute, int nIndex); // retail 825931B8: route waypoint accessor (16-byte entries)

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
