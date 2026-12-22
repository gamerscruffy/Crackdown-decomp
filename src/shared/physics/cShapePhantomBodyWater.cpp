// z:\rtw\depts\prog\libraries\shared\physics\cShapePhantomBodyWater.cpp (part: collidable lookup only so far)

extern long long* sub_8213BD00(long long* pOut, void* pObj, int nArg);

// retail 824EB0E8 (PROVISIONAL name): for a collidable of type 1 or 2 (byte +0x18) resolves the relative pointer at
// +0x10 and, when one of its 0x10-byte entries (array +0x44, count +0x48) has a null first word, returns the
// 64-bit value from sub_8213BD00; otherwise 0. Both type branches are identical (separate copies in retail).
long long cShapePhantomBodyWater_FindFreeSlot(char* pCollidable)
{
    long long nResult = 0;
    char cType = *(char*)(pCollidable + 0x18);
    if (cType != 1 && cType != 2)
        return 0;
    char* pData = pCollidable + *(int*)(pCollidable + 0x10);
    if (pData == 0)
        return 0;
    bool bFound = false;
    int nCount = *(int*)(pData + 0x48);
    int* pEntry = *(int**)(pData + 0x44);
    for (int i = 0; i < nCount; ++i, pEntry += 4)
    {
        if (*pEntry == 0)
        {
            bFound = true;
            break;
        }
    }
    if (bFound)
    {
        long long tmp[2];
        nResult = *sub_8213BD00(tmp, pData, 0);
    }
    return nResult;
}
