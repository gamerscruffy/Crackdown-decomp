// cMoveToAndEnterVehicleAgent (evidenced by the RetName string "MoveToAndEnterVehicleAgent"; agent base unmodelled)

// retail 8219AEE8 (no .pdata): RetName virtual of cMoveToAndEnterVehicleAgent (PROVISIONAL free-function form)
const char* cMoveToAndEnterVehicleAgent_RetName_8219AEE8(void* pThis)
{
    return "MoveToAndEnterVehicleAgent";
}

extern void sub_8219BB50(); // retail 8219BB50 (callback passed to the target's slot 6)

// retail 8219B440 (no .pdata) - PROVISIONAL name: forwards to virtual slot 6 (+0x18) of the object at (+0x68)->+0x1AC,
// passing callback 8219BB50 (tail call; the callee's result is returned).
void* cMoveToAndEnterVehicleAgent_ForwardSlot6_8219B440(char* pThis)
{
    void* pTarget = *(void**)(*(char**)(pThis + 0x68) + 0x1AC);
    typedef void* (*Fn)(void*, void (*)());
    return (*(Fn**)pTarget)[6](pTarget, sub_8219BB50);
}
