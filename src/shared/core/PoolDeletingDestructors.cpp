// Pool-allocated objects' scalar deleting destructors (retail 8247EB30 family; PROVISIONAL grouping and names).
// Each thunk runs the class destructor body, then (flags bit 0) returns the object to the global pool manager
// (virtual slot 5: Free(ptr, sizeFieldAtOffset4, poolTag)). Destructor bodies stay at their retail names.
struct cPoolManager { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void Free(void* p, unsigned short size, int tag); };
extern cPoolManager* g_pPoolManager; // retail 82D1AEE8

extern void Dtor_8247EBA0(void* pThis); // retail 8247EBA0
void* PoolDeletingDtor_8247EB30(void* pThis, unsigned nFlags)
{
    Dtor_8247EBA0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x15);
    return pThis;
}

extern void Dtor_8298D838(void* pThis); // retail 8298D838
void* PoolDeletingDtor_8247ED50(void* pThis, unsigned nFlags)
{
    Dtor_8298D838(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xc);
    return pThis;
}

extern void Dtor_8247F038(void* pThis); // retail 8247F038
void* PoolDeletingDtor_8247F0A8(void* pThis, unsigned nFlags)
{
    Dtor_8247F038(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x25);
    return pThis;
}

extern void Dtor_82480368(void* pThis); // retail 82480368
void* PoolDeletingDtor_824802F8(void* pThis, unsigned nFlags)
{
    Dtor_82480368(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}

extern void Dtor_824A0BA0(void* pThis); // retail 824A0BA0
void* PoolDeletingDtor_824804C0(void* pThis, unsigned nFlags)
{
    Dtor_824A0BA0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}

extern void Dtor_829880B0(void* pThis); // retail 829880B0
void* PoolDeletingDtor_82493478(void* pThis, unsigned nFlags)
{
    Dtor_829880B0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x2e);
    return pThis;
}

extern void Dtor_82498328(void* pThis); // retail 82498328
void* PoolDeletingDtor_824982B8(void* pThis, unsigned nFlags)
{
    Dtor_82498328(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x26);
    return pThis;
}

extern void Dtor_824803D0(void* pThis); // retail 824803D0
void* PoolDeletingDtor_8249E158(void* pThis, unsigned nFlags)
{
    Dtor_824803D0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}

extern void Dtor_8249ED80(void* pThis); // retail 8249ED80
void* PoolDeletingDtor_8249ED10(void* pThis, unsigned nFlags)
{
    Dtor_8249ED80(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}

extern void Dtor_82480268(void* pThis); // retail 82480268
void* PoolDeletingDtor_8249F8D8(void* pThis, unsigned nFlags)
{
    Dtor_82480268(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}

extern void Dtor_824F21E0(void* pThis); // retail 824F21E0
void* PoolDeletingDtor_824A0020(void* pThis, unsigned nFlags)
{
    Dtor_824F21E0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}

extern void Dtor_8298C730(void* pThis); // retail 8298C730
void* PoolDeletingDtor_82523B20(void* pThis, unsigned nFlags)
{
    Dtor_8298C730(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x26);
    return pThis;
}

extern void Dtor_8294F000(void* pThis); // retail 8294F000
#pragma optimize("s", on)
void* PoolDeletingDtor_8294F2B8(void* pThis, int nFlags)
{
    Dtor_8294F000(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x17);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8294F438(void* pThis); // retail 8294F438
#pragma optimize("s", on)
void* PoolDeletingDtor_8294F498(void* pThis, unsigned nFlags)
{
    Dtor_8294F438(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x17);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82950E08(void* pThis); // retail 82950E08
#pragma optimize("s", on)
void* PoolDeletingDtor_82950EE8(void* pThis, unsigned nFlags)
{
    Dtor_82950E08(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x17);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82953368(void* pThis); // retail 82953368
#pragma optimize("s", on)
void* PoolDeletingDtor_829534B0(void* pThis, unsigned nFlags)
{
    Dtor_82953368(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x17);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829539A8(void* pThis); // retail 829539A8
#pragma optimize("s", on)
void* PoolDeletingDtor_82953B18(void* pThis, unsigned nFlags)
{
    Dtor_829539A8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x17);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82954410(void* pThis); // retail 82954410
#pragma optimize("s", on)
void* PoolDeletingDtor_829545D8(void* pThis, unsigned nFlags)
{
    Dtor_82954410(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x17);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82957448(void* pThis); // retail 82957448
#pragma optimize("s", on)
void* PoolDeletingDtor_82957508(void* pThis, unsigned nFlags)
{
    Dtor_82957448(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82958AB8(void* pThis); // retail 82958AB8
#pragma optimize("s", on)
void* PoolDeletingDtor_82958BA0(void* pThis, unsigned nFlags)
{
    Dtor_82958AB8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82959450(void* pThis); // retail 82959450
#pragma optimize("s", on)
void* PoolDeletingDtor_829596F0(void* pThis, unsigned nFlags)
{
    Dtor_82959450(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82959A70(void* pThis); // retail 82959A70
#pragma optimize("s", on)
void* PoolDeletingDtor_82959B78(void* pThis, unsigned nFlags)
{
    Dtor_82959A70(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82959C28(void* pThis); // retail 82959C28
#pragma optimize("s", on)
void* PoolDeletingDtor_8295A058(void* pThis, unsigned nFlags)
{
    Dtor_82959C28(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8295A358(void* pThis); // retail 8295A358
#pragma optimize("s", on)
void* PoolDeletingDtor_8295A710(void* pThis, unsigned nFlags)
{
    Dtor_8295A358(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8295AED8(void* pThis); // retail 8295AED8
#pragma optimize("s", on)
void* PoolDeletingDtor_8295B3E8(void* pThis, unsigned nFlags)
{
    Dtor_8295AED8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8247EFC8(void* pThis); // retail 8247EFC8
#pragma optimize("s", on)
void* PoolDeletingDtor_8295B628(void* pThis, unsigned nFlags)
{
    Dtor_8247EFC8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8295B768(void* pThis); // retail 8295B768
#pragma optimize("s", on)
void* PoolDeletingDtor_8295BC70(void* pThis, unsigned nFlags)
{
    Dtor_8295B768(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8295B868(void* pThis); // retail 8295B868
#pragma optimize("s", on)
void* PoolDeletingDtor_8295BCD8(void* pThis, unsigned nFlags)
{
    Dtor_8295B868(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8295BDF0(void* pThis); // retail 8295BDF0
#pragma optimize("s", on)
void* PoolDeletingDtor_8295BFD0(void* pThis, unsigned nFlags)
{
    Dtor_8295BDF0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8295D0A8(void* pThis); // retail 8295D0A8
#pragma optimize("s", on)
void* PoolDeletingDtor_8295D178(void* pThis, unsigned nFlags)
{
    Dtor_8295D0A8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8295DB90(void* pThis); // retail 8295DB90
#pragma optimize("s", on)
void* PoolDeletingDtor_8295DC28(void* pThis, unsigned nFlags)
{
    Dtor_8295DB90(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8295DF80(void* pThis); // retail 8295DF80
#pragma optimize("s", on)
void* PoolDeletingDtor_8295E000(void* pThis, unsigned nFlags)
{
    Dtor_8295DF80(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8295E100(void* pThis); // retail 8295E100
#pragma optimize("s", on)
void* PoolDeletingDtor_8295E220(void* pThis, unsigned nFlags)
{
    Dtor_8295E100(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8295EFA0(void* pThis); // retail 8295EFA0
#pragma optimize("s", on)
void* PoolDeletingDtor_8295F280(void* pThis, unsigned nFlags)
{
    Dtor_8295EFA0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82963010(void* pThis); // retail 82963010
#pragma optimize("s", on)
void* PoolDeletingDtor_829634B0(void* pThis, unsigned nFlags)
{
    Dtor_82963010(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829639B8(void* pThis); // retail 829639B8
#pragma optimize("s", on)
void* PoolDeletingDtor_82967728(void* pThis, unsigned nFlags)
{
    Dtor_829639B8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x1c);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82967C50(void* pThis); // retail 82967C50
#pragma optimize("s", on)
void* PoolDeletingDtor_829686E0(void* pThis, unsigned nFlags)
{
    Dtor_82967C50(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x1c);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82969D68(void* pThis); // retail 82969D68
#pragma optimize("s", on)
void* PoolDeletingDtor_8296A088(void* pThis, unsigned nFlags)
{
    Dtor_82969D68(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x1c);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8296C340(void* pThis); // retail 8296C340
#pragma optimize("s", on)
void* PoolDeletingDtor_8296C570(void* pThis, unsigned nFlags)
{
    Dtor_8296C340(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x1c);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8296F210(void* pThis); // retail 8296F210
#pragma optimize("s", on)
void* PoolDeletingDtor_8296FAF0(void* pThis, unsigned nFlags)
{
    Dtor_8296F210(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x1c);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82977FC8(void* pThis); // retail 82977FC8
#pragma optimize("s", on)
void* PoolDeletingDtor_82978198(void* pThis, unsigned nFlags)
{
    Dtor_82977FC8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x1c);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82983898(void* pThis); // retail 82983898
#pragma optimize("s", on)
void* PoolDeletingDtor_82983F48(void* pThis, unsigned nFlags)
{
    Dtor_82983898(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x2c);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8298D190(void* pThis); // retail 8298D190
#pragma optimize("s", on)
void* PoolDeletingDtor_82986EA0(void* pThis, unsigned nFlags)
{
    Dtor_8298D190(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x2e);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82986D60(void* pThis); // retail 82986D60
#pragma optimize("s", on)
void* PoolDeletingDtor_82986F08(void* pThis, unsigned nFlags)
{
    Dtor_82986D60(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x12);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82987608(void* pThis); // retail 82987608
#pragma optimize("s", on)
void* PoolDeletingDtor_829879F0(void* pThis, unsigned nFlags)
{
    Dtor_82987608(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x2e);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829880B0(void* pThis); // retail 829880B0
#pragma optimize("s", on)
void* PoolDeletingDtor_82988730(void* pThis, unsigned nFlags)
{
    Dtor_829880B0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x2e);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82989360(void* pThis); // retail 82989360
#pragma optimize("s", on)
void* PoolDeletingDtor_829895B0(void* pThis, unsigned nFlags)
{
    Dtor_82989360(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x2a);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8298B828(void* pThis); // retail 8298B828
#pragma optimize("s", on)
void* PoolDeletingDtor_8298A260(void* pThis, unsigned nFlags)
{
    Dtor_8298B828(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x2a);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8298A388(void* pThis); // retail 8298A388
#pragma optimize("s", on)
void* PoolDeletingDtor_8298A7A0(void* pThis, unsigned nFlags)
{
    Dtor_8298A388(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x2c);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8298AA20(void* pThis); // retail 8298AA20
#pragma optimize("s", on)
void* PoolDeletingDtor_8298AAC0(void* pThis, unsigned nFlags)
{
    Dtor_8298AA20(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x29);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8298C730(void* pThis); // retail 8298C730
#pragma optimize("s", on)
void* PoolDeletingDtor_8298C810(void* pThis, unsigned nFlags)
{
    Dtor_8298C730(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x26);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8298C9D0(void* pThis); // retail 8298C9D0
#pragma optimize("s", on)
void* PoolDeletingDtor_8298CBE8(void* pThis, unsigned nFlags)
{
    Dtor_8298C9D0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x29);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8298D838(void* pThis); // retail 8298D838
#pragma optimize("s", on)
void* PoolDeletingDtor_8298DE68(void* pThis, unsigned nFlags)
{
    Dtor_8298D838(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xc);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8298F2D8(void* pThis); // retail 8298F2D8
#pragma optimize("s", on)
void* PoolDeletingDtor_8298F7D0(void* pThis, unsigned nFlags)
{
    Dtor_8298F2D8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x2e);
    return pThis;
}
#pragma optimize("", on)

extern void gap_829912B8(void* pThis);
#pragma optimize("s", on)
void* PoolDeletingDtor_8298F978(void* pThis, unsigned nFlags)
{
    gap_829912B8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x2b);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82990B48(void* pThis); // retail 82990B48
#pragma optimize("s", on)
void* PoolDeletingDtor_82990C30(void* pThis, unsigned nFlags)
{
    Dtor_82990B48(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x29);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82992270(void* pThis); // retail 82992270
#pragma optimize("s", on)
void* PoolDeletingDtor_82992318(void* pThis, unsigned nFlags)
{
    Dtor_82992270(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x29);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829925A0(void* pThis); // retail 829925A0
#pragma optimize("s", on)
void* PoolDeletingDtor_82992618(void* pThis, unsigned nFlags)
{
    Dtor_829925A0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x29);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82992680(void* pThis); // retail 82992680
#pragma optimize("s", on)
void* PoolDeletingDtor_82992740(void* pThis, unsigned nFlags)
{
    Dtor_82992680(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x29);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82992E78(void* pThis); // retail 82992E78
#pragma optimize("s", on)
void* PoolDeletingDtor_82992FA8(void* pThis, unsigned nFlags)
{
    Dtor_82992E78(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x29);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82993420(void* pThis); // retail 82993420
#pragma optimize("s", on)
void* PoolDeletingDtor_829934A0(void* pThis, unsigned nFlags)
{
    Dtor_82993420(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x29);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8299CB00(void* pThis); // retail 8299CB00
#pragma optimize("s", on)
void* PoolDeletingDtor_8299CBE8(void* pThis, unsigned nFlags)
{
    Dtor_8299CB00(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x1f);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8299E790(void* pThis); // retail 8299E790
#pragma optimize("s", on)
void* PoolDeletingDtor_8299E950(void* pThis, unsigned nFlags)
{
    Dtor_8299E790(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x2f);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8299C998(void* pThis); // retail 8299C998
#pragma optimize("s", on)
void* PoolDeletingDtor_829A1958(void* pThis, unsigned nFlags)
{
    Dtor_8299C998(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x29);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829A5898(void* pThis); // retail 829A5898
#pragma optimize("s", on)
void* PoolDeletingDtor_829A5A98(void* pThis, unsigned nFlags)
{
    Dtor_829A5898(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x29);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829B9688(void* pThis); // retail 829B9688
#pragma optimize("s", on)
void* PoolDeletingDtor_829BA718(void* pThis, unsigned nFlags)
{
    Dtor_829B9688(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x12);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829BE990(void* pThis); // retail 829BE990
#pragma optimize("s", on)
void* PoolDeletingDtor_829BEB40(void* pThis, unsigned nFlags)
{
    Dtor_829BE990(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x12);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829C3FA0(void* pThis); // retail 829C3FA0
#pragma optimize("s", on)
void* PoolDeletingDtor_829C5798(void* pThis, unsigned nFlags)
{
    Dtor_829C3FA0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x1e);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829D4230(void* pThis); // retail 829D4230
#pragma optimize("s", on)
void* PoolDeletingDtor_829D47E0(void* pThis, unsigned nFlags)
{
    Dtor_829D4230(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x31);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829DA418(void* pThis); // retail 829DA418
#pragma optimize("s", on)
void* PoolDeletingDtor_829DA670(void* pThis, unsigned nFlags)
{
    Dtor_829DA418(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82AB1520(void* pThis); // retail 82AB1520
#pragma optimize("s", on)
void* PoolDeletingDtor_829DAC30(void* pThis, unsigned nFlags)
{
    Dtor_82AB1520(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x26);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829DAF68(void* pThis); // retail 829DAF68
#pragma optimize("s", on)
void* PoolDeletingDtor_829DB098(void* pThis, unsigned nFlags)
{
    Dtor_829DAF68(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829DC0E0(void* pThis); // retail 829DC0E0
#pragma optimize("s", on)
void* PoolDeletingDtor_829DC260(void* pThis, unsigned nFlags)
{
    Dtor_829DC0E0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x24);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829DC2E8(void* pThis); // retail 829DC2E8
#pragma optimize("s", on)
void* PoolDeletingDtor_829DC3E8(void* pThis, unsigned nFlags)
{
    Dtor_829DC2E8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xc);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829DCB70(void* pThis); // retail 829DCB70
#pragma optimize("s", on)
void* PoolDeletingDtor_829DCC50(void* pThis, unsigned nFlags)
{
    Dtor_829DCB70(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xc);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829DCCD8(void* pThis); // retail 829DCCD8
#pragma optimize("s", on)
void* PoolDeletingDtor_829DCD60(void* pThis, unsigned nFlags)
{
    Dtor_829DCCD8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xc);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829DDE78(void* pThis); // retail 829DDE78
#pragma optimize("s", on)
void* PoolDeletingDtor_829DDFB8(void* pThis, unsigned nFlags)
{
    Dtor_829DDE78(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829DE118(void* pThis); // retail 829DE118
#pragma optimize("s", on)
void* PoolDeletingDtor_829DE2A0(void* pThis, unsigned nFlags)
{
    Dtor_829DE118(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829DE648(void* pThis); // retail 829DE648
#pragma optimize("s", on)
void* PoolDeletingDtor_829DE7C8(void* pThis, unsigned nFlags)
{
    Dtor_829DE648(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829DEA78(void* pThis); // retail 829DEA78
#pragma optimize("s", on)
void* PoolDeletingDtor_829DECF8(void* pThis, unsigned nFlags)
{
    Dtor_829DEA78(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829DFB30(void* pThis); // retail 829DFB30
#pragma optimize("s", on)
void* PoolDeletingDtor_829DFD70(void* pThis, unsigned nFlags)
{
    Dtor_829DFB30(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829E1630(void* pThis); // retail 829E1630
#pragma optimize("s", on)
void* PoolDeletingDtor_829E1758(void* pThis, unsigned nFlags)
{
    Dtor_829E1630(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829E2320(void* pThis); // retail 829E2320
#pragma optimize("s", on)
void* PoolDeletingDtor_829E2448(void* pThis, unsigned nFlags)
{
    Dtor_829E2320(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829E31C0(void* pThis); // retail 829E31C0
#pragma optimize("s", on)
void* PoolDeletingDtor_829E32E8(void* pThis, unsigned nFlags)
{
    Dtor_829E31C0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829E37D0(void* pThis); // retail 829E37D0
#pragma optimize("s", on)
void* PoolDeletingDtor_829E3960(void* pThis, unsigned nFlags)
{
    Dtor_829E37D0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829E3B80(void* pThis); // retail 829E3B80
#pragma optimize("s", on)
void* PoolDeletingDtor_829E3E78(void* pThis, unsigned nFlags)
{
    Dtor_829E3B80(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x15);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829E3D10(void* pThis); // retail 829E3D10
#pragma optimize("s", on)
void* PoolDeletingDtor_829E3F48(void* pThis, unsigned nFlags)
{
    Dtor_829E3D10(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829E4D68(void* pThis); // retail 829E4D68
#pragma optimize("s", on)
void* PoolDeletingDtor_829E4E90(void* pThis, unsigned nFlags)
{
    Dtor_829E4D68(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829E5458(void* pThis); // retail 829E5458
#pragma optimize("s", on)
void* PoolDeletingDtor_829E5580(void* pThis, unsigned nFlags)
{
    Dtor_829E5458(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829E5A30(void* pThis); // retail 829E5A30
#pragma optimize("s", on)
void* PoolDeletingDtor_829E5D98(void* pThis, unsigned nFlags)
{
    Dtor_829E5A30(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xe);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829E5F20(void* pThis); // retail 829E5F20
#pragma optimize("s", on)
void* PoolDeletingDtor_829E6098(void* pThis, unsigned nFlags)
{
    Dtor_829E5F20(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xe);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829E6500(void* pThis); // retail 829E6500
#pragma optimize("s", on)
void* PoolDeletingDtor_829E66E0(void* pThis, unsigned nFlags)
{
    Dtor_829E6500(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829E67F8(void* pThis); // retail 829E67F8
#pragma optimize("s", on)
void* PoolDeletingDtor_829E69B8(void* pThis, unsigned nFlags)
{
    Dtor_829E67F8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x15);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829EC278(void* pThis); // retail 829EC278
#pragma optimize("s", on)
void* PoolDeletingDtor_829EC7C8(void* pThis, unsigned nFlags)
{
    Dtor_829EC278(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829ECC20(void* pThis); // retail 829ECC20
#pragma optimize("s", on)
void* PoolDeletingDtor_829ED7A0(void* pThis, unsigned nFlags)
{
    Dtor_829ECC20(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829EF3A8(void* pThis); // retail 829EF3A8
#pragma optimize("s", on)
void* PoolDeletingDtor_829EF410(void* pThis, unsigned nFlags)
{
    Dtor_829EF3A8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829EF940(void* pThis); // retail 829EF940
#pragma optimize("s", on)
void* PoolDeletingDtor_829EFA00(void* pThis, unsigned nFlags)
{
    Dtor_829EF940(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_824F21E0(void* pThis); // retail 824F21E0
#pragma optimize("s", on)
void* PoolDeletingDtor_829F00B0(void* pThis, unsigned nFlags)
{
    Dtor_824F21E0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_824803D0(void* pThis); // retail 824803D0
#pragma optimize("s", on)
void* PoolDeletingDtor_829F0B78(void* pThis, unsigned nFlags)
{
    Dtor_824803D0(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82480208(void* pThis); // retail 82480208
#pragma optimize("s", on)
void* PoolDeletingDtor_829F0F80(void* pThis, unsigned nFlags)
{
    Dtor_82480208(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82480268(void* pThis); // retail 82480268
#pragma optimize("s", on)
void* PoolDeletingDtor_829F1490(void* pThis, unsigned nFlags)
{
    Dtor_82480268(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xb);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829F1920(void* pThis); // retail 829F1920
#pragma optimize("s", on)
void* PoolDeletingDtor_829F1A70(void* pThis, unsigned nFlags)
{
    Dtor_829F1920(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829F2920(void* pThis); // retail 829F2920
#pragma optimize("s", on)
void* PoolDeletingDtor_829F2DC0(void* pThis, unsigned nFlags)
{
    Dtor_829F2920(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829F3068(void* pThis); // retail 829F3068
#pragma optimize("s", on)
void* PoolDeletingDtor_829F3168(void* pThis, unsigned nFlags)
{
    Dtor_829F3068(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_8294F000(void* pThis); // retail 8294F000
#pragma optimize("s", on)
void* PoolDeletingDtor_829F3540(void* pThis, unsigned nFlags)
{
    Dtor_8294F000(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x17);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829FA588(void* pThis); // retail 829FA588
#pragma optimize("s", on)
void* PoolDeletingDtor_829FA850(void* pThis, unsigned nFlags)
{
    Dtor_829FA588(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829FAE58(void* pThis); // retail 829FAE58
#pragma optimize("s", on)
void* PoolDeletingDtor_829FB000(void* pThis, unsigned nFlags)
{
    Dtor_829FAE58(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829FB818(void* pThis); // retail 829FB818
#pragma optimize("s", on)
void* PoolDeletingDtor_829FBAE0(void* pThis, unsigned nFlags)
{
    Dtor_829FB818(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829FC3D8(void* pThis); // retail 829FC3D8
#pragma optimize("s", on)
void* PoolDeletingDtor_829FC4C0(void* pThis, unsigned nFlags)
{
    Dtor_829FC3D8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x32);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_829FFA10(void* pThis); // retail 829FFA10
#pragma optimize("s", on)
void* PoolDeletingDtor_829FFBB0(void* pThis, unsigned nFlags)
{
    Dtor_829FFA10(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0xd);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82AA9CA8(void* pThis); // retail 82AA9CA8
#pragma optimize("s", on)
void* PoolDeletingDtor_82AA9D80(void* pThis, unsigned nFlags)
{
    Dtor_82AA9CA8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x15);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82AAA270(void* pThis); // retail 82AAA270
#pragma optimize("s", on)
void* PoolDeletingDtor_82AAA7D8(void* pThis, unsigned nFlags)
{
    Dtor_82AAA270(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x12);
    return pThis;
}
#pragma optimize("", on)

extern void Dtor_82AAAFB8(void* pThis); // retail 82AAAFB8
#pragma optimize("s", on)
void* PoolDeletingDtor_82AAB1C0(void* pThis, unsigned nFlags)
{
    Dtor_82AAAFB8(pThis);
    if (nFlags & 1)
        g_pPoolManager->Free(pThis, *(unsigned short*)((char*)pThis + 4), 0x12);
    return pThis;
}
#pragma optimize("", on)
