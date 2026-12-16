// HUD container helpers (PROVISIONAL names)

typedef void (*DtorFn)(int* pThis, int nFlags);

// retail 82400D98: invoke slot 0 (destructor, flags 0) on each 0x164-byte element from +0x10 up to the end pointer at +0
void HUDElementArray_DestroyAll_82400D98(int* pArray)
{
    int* pEnd = (int*)*pArray;
    int* pElem = pArray + 4;
    while (pElem != pEnd)
    {
        int* pCur = pElem;
        pElem += 0x59;
        (**(DtorFn**)pCur)(pCur, 0);
    }
}

// retail 82400EE0: same walk with 0x10C-byte elements
void HUDElementArray_DestroyAll_82400EE0(int* pArray)
{
    int* pEnd = (int*)*pArray;
    int* pElem = pArray + 4;
    while (pElem != pEnd)
    {
        int* pCur = pElem;
        pElem += 0x43;
        (**(DtorFn**)pCur)(pCur, 0);
    }
}
