// z:\rtw\depts\prog\libraries\shared\activitymanager\cResourceHelper.cpp (raw-offset pass)

extern void sub_82132610(void* pThis);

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
            sub_82132610(pThis);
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
