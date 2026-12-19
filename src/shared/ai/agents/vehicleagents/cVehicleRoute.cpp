// z:\rtw\depts\prog\libraries\shared\ai\agents\vehicleagents\cVehicleRoute.cpp (part)

extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine); // operator new (file/line)
extern void sub_821D4760(char* pList, void* pWhere, void* pNodeSlot);     // list insert (node pointer passed by address)

static const char s_cVehicleRoute_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\agents\\vehicleagents\\cVehicleRoute.cpp";

// retail 821B7840 - PROVISIONAL name: append a route point (xyz, 1.0f, two args) node to the route's std::list at this+0 (head at +4, iterator at +0x3C, flag at +0x44).
void AI_cVehicleRoute_AddPoint_821B7840(char* pThis, const float* pPos, int nArg1, int nArg2)
{
    float* pNode = (float*)sub_82381650(0x20, 0x26, s_cVehicleRoute_File, 0x316);
    if (pNode != 0)
    {
        pNode[0] = pPos[0];
        pNode[1] = pPos[1];
        pNode[2] = pPos[2];
        ((int*)pNode)[4] = nArg1;
        ((int*)pNode)[5] = nArg2;
        ((int*)pNode)[6] = 0;
        pNode[3] = 1.0f;
    }
    void* pSlot = pNode;
    sub_821D4760(pThis, *(void**)(pThis + 4), &pSlot);
    if (pThis[0x44] != 0)
    {
        char* pIter = *(char**)(pThis + 0x3C);
        char* pHead = *(char**)(pThis + 4);
        if (*(int*)(pIter + 8) == *(int*)(*(char**)(pHead + 4) + 8))
        {
            pThis[0x44] = 1;
        }
        else
        {
            pThis[0x44] = 0;
            *(void**)(pThis + 0x3C) = **(void***)(pThis + 0x3C);
        }
    }
}
