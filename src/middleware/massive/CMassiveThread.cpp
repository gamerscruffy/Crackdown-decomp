// Massive ad client SDK (third-party); PROVISIONAL raw-offset model of the worker thread wrapper (HANDLE at +0x14).
// PROVISIONAL class name: no name string found.
extern void* sub_82743030(void* pAttr, unsigned nStack, void* pStart, void* pParam, unsigned nFlags, unsigned* pId); // CreateThread
extern unsigned sub_82743350(void* hThread);                                                                         // ResumeThread

// retail 82AA39B8 - PROVISIONAL name: create and resume the worker thread if not already running
int AI_CMassiveThread_Start_82AA39B8(char* pThis, void* pStart, void* pParam)
{
    int nResult = 0;
    if (*(int*)(pThis + 0x14) == 0)
    {
        unsigned nThreadId = 0;
        void* hThread = sub_82743030(0, 0, pStart, pParam, 0, &nThreadId);
        *(void**)(pThis + 0x14) = hThread;
        if (hThread == 0)
        {
            nResult = 0;
        }
        else
        {
            sub_82743350(hThread);
            nResult = 1;
        }
    }
    return nResult;
}
