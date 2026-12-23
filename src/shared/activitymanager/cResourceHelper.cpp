// z:\rtw\depts\prog\libraries\shared\activitymanager\cResourceHelper.cpp (raw-offset pass)

int cResourceHelper_RequestResources_82132610(char* pThis);
extern int g_n830747B4; // retail 830747B4 (key passed to the sub-object's vtbl+4)

// retail 82132610: PROVISIONAL name; unless flag bit 1 of the byte at +0xBB is set, requests resource type 0x1E through
// virtual slot +0x78 and polls the sub-object at +0x34 (vtbl+4); when that reports ready, clears the field at +0x178.
// Returns the slot's result, or 1 when the flag was set.
int cResourceHelper_RequestResources_82132610(char* pThis)
{
    int nResult = 1;
    if ((*(unsigned char*)(pThis + 0xBB) & 2) == 0)
    {
        void** pVtbl = *(void***)pThis;
        nResult = ((int (*)(void*, int))pVtbl[0x78 / 4])(pThis, 0x1E);
        void* pSub = pThis + 0x34;
        void** pSubVtbl = *(void***)pSub;
        char cReady = ((char (*)(void*, int))pSubVtbl[1])(pSub, g_n830747B4);
        if (cReady != 0)
        {
            *(int*)(pThis + 0x178) = 0;
        }
    }
    return nResult;
}

// retail 821327D8: PROVISIONAL name; polls the resource state (vtbl+4 with key 0x1E) of the sub-object at +0x98+0x18
void cResourceHelper_Update_821327D8(char* pThis)
{
    if (*(char**)(pThis + 0x98) != 0)
    {
        void** pSub = (void**)(*(char**)(pThis + 0x98) + 0x18);
        void** pVtbl = (void**)*pSub;
        unsigned int nState = ((unsigned int (*)(void*, int))pVtbl[1])(pSub, 0x1E);
        switch (nState)
        {
        case 0:
            cResourceHelper_RequestResources_82132610(pThis);
            return;
        case 6:
        case 7:
        case 8:
            ((void (*)(void*, int, int))pVtbl[0])(pSub, 0x1E, 0);
            return;
        default:
            break;
        }
    }
}

extern void sub_821326B0(char* pThis);

// retail 821328A8: PROVISIONAL name; same as _Update_821327D8 but polls resource key 1 and requests via 821326B0
void cResourceHelper_Update_821328A8(char* pThis)
{
    if (*(char**)(pThis + 0x98) != 0)
    {
        void** pSub = (void**)(*(char**)(pThis + 0x98) + 0x18);
        void** pVtbl = (void**)*pSub;
        unsigned int nState = ((unsigned int (*)(void*, int))pVtbl[1])(pSub, 1);
        switch (nState)
        {
        case 0:
            sub_821326B0(pThis);
            return;
        case 6:
        case 7:
        case 8:
            ((void (*)(void*, int, int))pVtbl[0])(pSub, 1, 0);
            return;
        default:
            break;
        }
    }
}
