// cMoveToAndPickUpItemAgent (evidenced by the RetName string "MoveToAndPickUpItemAgent"; agent base unmodelled)

// retail 821928F8 (no .pdata): RetName virtual of cMoveToAndPickUpItemAgent (PROVISIONAL free-function form)
const char* cMoveToAndPickUpItemAgent_RetName_821928F8(void* pThis)
{
    return "MoveToAndPickUpItemAgent";
}

extern void sub_8219C758(); // retail 8219C758 (callback passed to the target's slot 6)

// retail 8219C020 (no .pdata) - PROVISIONAL name: forwards to virtual slot 6 (+0x18) of the object at (+0x68)->+0x1AC,
// passing callback 8219C758 (tail call; the callee's result is returned).
void* cMoveToAndPickUpItemAgent_ForwardSlot6_8219C020(char* pThis)
{
    void* pTarget = *(void**)(*(char**)(pThis + 0x68) + 0x1AC);
    typedef void* (*Fn)(void*, void (*)());
    return (*(Fn**)pTarget)[6](pTarget, sub_8219C758);
}

// retail 82192908 - PROVISIONAL name: true when the XZ offset (pPos - pRef) lies within +-fHalfA along the axis pAxisA and within +-fHalfB along the axis pAxisB.
bool cMoveToAndPickUpItemAgent_IsWithinBox_82192908(void* pUnused, float fHalfA, float fHalfB, const float* pPos, const float* pRef, const float* pAxisA, const float* pAxisB)
{
    float fDX = pPos[0] - pRef[0];
    float fDZ = pPos[2] - pRef[2];
    float fA = pAxisA[0] * fDX + pAxisA[2] * fDZ;
    if (fA > fHalfA)
        return false;
    if (fA < -fHalfA)
        return false;
    float fB = pAxisB[0] * fDX + pAxisB[2] * fDZ;
    if (fB > fHalfB)
        return false;
    if (fB < -fHalfB)
        return false;
    return true;
}
