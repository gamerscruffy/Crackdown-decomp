// ai\cAiTimeEstimate (part: singleton accessor). Class layout not modelled (size 0x54); names PROVISIONAL.
#include "cAiTimeEstimate.h"

struct sAiTimeEstimate_Raw { char b[0x54]; };
void* sub_82185520(unsigned int nSize); // retail 82185520 (pool allocate)
extern void* sub_82A13778(void* pMem); // retail 82A13778 (constructor)
void* g_pAiTimeEstimate_82D1FF10; // retail 82D1FF10 (PROVISIONAL name)

// retail 82A13D68: creates the singleton on first use.
void* sub_82A13D68()
{
    if (!g_pAiTimeEstimate_82D1FF10)
    {
        void* p = sub_82185520(0x54);
        void* pObj;
        if (p)
            pObj = sub_82A13778(p);
        else
            pObj = 0;
        g_pAiTimeEstimate_82D1FF10 = pObj;
    }
    return g_pAiTimeEstimate_82D1FF10;
}
