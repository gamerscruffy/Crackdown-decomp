#include "crowdConcatRead.h"

// Crowd test bed (Crowd/Crowd/testbedRTW.cpp). Not modeled yet.

// retail 823458B8 - PROVISIONAL name: same body as 82332488 (reads the next crowdConcat.ccf record into a new physical block).
void* CrowdTestbed_ReadConcatRecord_823458B8()
{
    return CrowdConcat_ReadNext();
}

extern const char* g_apszBasePoseNames_82BAA240[6];           // retail 82BAA240 (writable data: base pose file names)
extern char* g_apBasePoseData_83057BA0[6];                    // retail 83057BA0 (loaded base pose records)
extern const char g_szBasePoseDir_82096A98[0x20];             // retail 82096A98 "game:\crowd\crowd\baseposeanim\"

// retail 82345DB8 - PROVISIONAL name: loads the six base pose animation records from crowdConcat.ccf and relocates their internal offsets (header +8 and +0xC, then each +0xC entry) to absolute pointers.
void CrowdTestbed_LoadBasePoses_82345DB8()
{
    char szDir[0x20];
    char szPath[0x100];
    memcpy(szDir, g_szBasePoseDir_82096A98, 0x20);
    for (unsigned int i = 0; i < 6; i++)
    {
        char* d = szPath;
        const char* s = szDir;
        char c;
        do { c = *s++; *d++ = c; } while (c != '\0');
        d = szPath;
        while (*d != '\0') d++;
        s = g_apszBasePoseNames_82BAA240[i];
        do { c = *s++; *d++ = c; } while (c != '\0');

        unsigned int* p = (unsigned int*)CrowdTestbed_ReadConcatRecord_823458B8();
        p[2] += (unsigned int)p;
        p[3] += (unsigned int)p;
        for (unsigned int j = 0; j < p[0]; j++)
        {
            unsigned int* q = (unsigned int*)(p[3] + j * 4);
            *q += (unsigned int)p;
        }
        g_apBasePoseData_83057BA0[i] = (char*)p;
    }
}
