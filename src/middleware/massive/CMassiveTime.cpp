// Massive ad client SDK (third-party); PROVISIONAL raw-offset model. Base is the SDK's base object (ctor 82A9B0C0(this, name)).
extern void* sub_82A9B0C0(void* pThis, const char* pName);
extern const char Glob_8205F7B8[]; // "CMassiveTime"
extern void* Vtbl_820624CC;

// retail 82A991D8 - CMassiveTime::CMassiveTime (name from the base-object string)
void* AI_CMassiveTime_Construct_82A991D8(char* pThis)
{
    sub_82A9B0C0(pThis, Glob_8205F7B8);
    *(unsigned long long*)(pThis + 0x18) = 0;
    *(void***)pThis = &Vtbl_820624CC;
    *(unsigned long long*)(pThis + 0x20) = 0;
    return pThis;
}
