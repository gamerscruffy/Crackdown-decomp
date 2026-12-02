// Shutdown thunks for global singletons held in pointers at 82DE28xx: call virtual slot 2 (shutdown, one argument),
// then release the two sub-blocks at +0x3C / +0x40 and finish with the two trailing cleanups. Always returns true.
// PROVISIONAL names; the pointer globals keep their retail addresses.
class cGlobalSystem { public: virtual void vf0(); virtual void vf1(); virtual void Shutdown(int nArg); char pad[0x30]; void* m_pBlockA; void* m_pBlockB; };
extern void* StaticCall_82938818(void*); // retail 82938818
extern void* StaticCall_829387E8(void*); // retail 829387E8
extern void StaticCall_8293D600(); // retail 8293D600
extern void StaticCall_8293EBD8(); // retail 8293EBD8

extern cGlobalSystem* g_pGlobalSystem_82DE2808; // retail 82DE2808
extern cGlobalSystem* g_pGlobalSystem_82DE280C; // retail 82DE280C
extern cGlobalSystem* g_pGlobalSystem_82DE2810; // retail 82DE2810
extern cGlobalSystem* g_pGlobalSystem_82DE2814; // retail 82DE2814
extern cGlobalSystem* g_pGlobalSystem_82DE2818; // retail 82DE2818
extern cGlobalSystem* g_pGlobalSystem_82DE40CC; // retail 82DE40CC
extern cGlobalSystem* g_pGlobalSystem_82DE40D0; // retail 82DE40D0
extern cGlobalSystem* g_pGlobalSystem_82DE40D4; // retail 82DE40D4
extern cGlobalSystem* g_pGlobalSystem_82DE40D8; // retail 82DE40D8
extern cGlobalSystem* g_pGlobalSystem_82DE40DC; // retail 82DE40DC
extern cGlobalSystem* g_pGlobalSystem_82DE418C; // retail 82DE418C
extern cGlobalSystem* g_pGlobalSystem_82DE4194; // retail 82DE4194
extern cGlobalSystem* g_pGlobalSystem_82DE4204; // retail 82DE4204
extern cGlobalSystem* g_pGlobalSystem_82DE422C; // retail 82DE422C
extern cGlobalSystem* g_pGlobalSystem_82DE4230; // retail 82DE4230
extern cGlobalSystem* g_pGlobalSystem_82DE4234; // retail 82DE4234
extern cGlobalSystem* g_pGlobalSystem_82DE4238; // retail 82DE4238
extern cGlobalSystem* g_pGlobalSystem_82DE423C; // retail 82DE423C
extern cGlobalSystem* g_pGlobalSystem_82DE4240; // retail 82DE4240
extern cGlobalSystem* g_pGlobalSystem_82DE4244; // retail 82DE4244
extern cGlobalSystem* g_pGlobalSystem_82DE4248; // retail 82DE4248
extern cGlobalSystem* g_pGlobalSystem_82DE424C; // retail 82DE424C
extern cGlobalSystem* g_pGlobalSystem_82DE4250; // retail 82DE4250
extern cGlobalSystem* g_pGlobalSystem_82DE4254; // retail 82DE4254
extern cGlobalSystem* g_pGlobalSystem_82DE4258; // retail 82DE4258
extern cGlobalSystem* g_pGlobalSystem_82DE4288; // retail 82DE4288
extern cGlobalSystem* g_pGlobalSystem_82DE4290; // retail 82DE4290
extern cGlobalSystem* g_pGlobalSystem_82DE4294; // retail 82DE4294
extern cGlobalSystem* g_pGlobalSystem_82DE42A4; // retail 82DE42A4
extern cGlobalSystem* g_pGlobalSystem_82DE42B0; // retail 82DE42B0
extern cGlobalSystem* g_pGlobalSystem_82DE42B4; // retail 82DE42B4
extern cGlobalSystem* g_pGlobalSystem_82DE42B8; // retail 82DE42B8
extern cGlobalSystem* g_pGlobalSystem_82DE42BC; // retail 82DE42BC
extern cGlobalSystem* g_pGlobalSystem_82DE42C0; // retail 82DE42C0
extern cGlobalSystem* g_pGlobalSystem_82DE42C4; // retail 82DE42C4
extern cGlobalSystem* g_pGlobalSystem_82DE42C8; // retail 82DE42C8
extern cGlobalSystem* g_pGlobalSystem_82DE42CC; // retail 82DE42CC
extern cGlobalSystem* g_pGlobalSystem_82DE42D0; // retail 82DE42D0
extern cGlobalSystem* g_pGlobalSystem_82DE42D4; // retail 82DE42D4
extern cGlobalSystem* g_pGlobalSystem_82DE42D8; // retail 82DE42D8
extern cGlobalSystem* g_pGlobalSystem_82DE42DC; // retail 82DE42DC
extern cGlobalSystem* g_pGlobalSystem_82DE42E0; // retail 82DE42E0
extern cGlobalSystem* g_pGlobalSystem_82DE42E4; // retail 82DE42E4
extern cGlobalSystem* g_pGlobalSystem_82DE42E8; // retail 82DE42E8
extern cGlobalSystem* g_pGlobalSystem_82DE42EC; // retail 82DE42EC
extern cGlobalSystem* g_pGlobalSystem_82DE42F0; // retail 82DE42F0
extern cGlobalSystem* g_pGlobalSystem_82DE42FC; // retail 82DE42FC
extern cGlobalSystem* g_pGlobalSystem_82DE4310; // retail 82DE4310
extern cGlobalSystem* g_pGlobalSystem_82DE4314; // retail 82DE4314
extern cGlobalSystem* g_pGlobalSystem_82DE4320; // retail 82DE4320
extern cGlobalSystem* g_pGlobalSystem_82DE4324; // retail 82DE4324
extern cGlobalSystem* g_pGlobalSystem_82DE4328; // retail 82DE4328
extern cGlobalSystem* g_pGlobalSystem_82DE432C; // retail 82DE432C
extern cGlobalSystem* g_pGlobalSystem_82DE4330; // retail 82DE4330
extern cGlobalSystem* g_pGlobalSystem_82DE4334; // retail 82DE4334
extern cGlobalSystem* g_pGlobalSystem_82DE4348; // retail 82DE4348
extern cGlobalSystem* g_pGlobalSystem_82DE434C; // retail 82DE434C
extern cGlobalSystem* g_pGlobalSystem_82DE4350; // retail 82DE4350
extern cGlobalSystem* g_pGlobalSystem_82DE4354; // retail 82DE4354
extern cGlobalSystem* g_pGlobalSystem_82DE4358; // retail 82DE4358
extern cGlobalSystem* g_pGlobalSystem_82DE435C; // retail 82DE435C
extern cGlobalSystem* g_pGlobalSystem_82DE4360; // retail 82DE4360
extern cGlobalSystem* g_pGlobalSystem_82DE4364; // retail 82DE4364
extern cGlobalSystem* g_pGlobalSystem_82DE4368; // retail 82DE4368
extern cGlobalSystem* g_pGlobalSystem_82DE439C; // retail 82DE439C
extern cGlobalSystem* g_pGlobalSystem_82DE43A0; // retail 82DE43A0
extern cGlobalSystem* g_pGlobalSystem_82DE43A4; // retail 82DE43A4
extern cGlobalSystem* g_pGlobalSystem_82DE43A8; // retail 82DE43A8
extern cGlobalSystem* g_pGlobalSystem_82DE43AC; // retail 82DE43AC
extern cGlobalSystem* g_pGlobalSystem_82DE43B0; // retail 82DE43B0
extern cGlobalSystem* g_pGlobalSystem_82DE43B4; // retail 82DE43B4
extern cGlobalSystem* g_pGlobalSystem_82DE43B8; // retail 82DE43B8
extern cGlobalSystem* g_pGlobalSystem_82DE43BC; // retail 82DE43BC
extern cGlobalSystem* g_pGlobalSystem_82DE43C0; // retail 82DE43C0
extern cGlobalSystem* g_pGlobalSystem_82DE43C4; // retail 82DE43C4
extern cGlobalSystem* g_pGlobalSystem_82DE43C8; // retail 82DE43C8
extern cGlobalSystem* g_pGlobalSystem_82DE43CC; // retail 82DE43CC
extern cGlobalSystem* g_pGlobalSystem_82DE43D0; // retail 82DE43D0
extern cGlobalSystem* g_pGlobalSystem_82DE43D4; // retail 82DE43D4
extern cGlobalSystem* g_pGlobalSystem_82DE43D8; // retail 82DE43D8
extern cGlobalSystem* g_pGlobalSystem_82DE43DC; // retail 82DE43DC
extern cGlobalSystem* g_pGlobalSystem_82DE43E0; // retail 82DE43E0
extern cGlobalSystem* g_pGlobalSystem_82DE43E4; // retail 82DE43E4
extern cGlobalSystem* g_pGlobalSystem_82DE43E8; // retail 82DE43E8
extern cGlobalSystem* g_pGlobalSystem_82DE43EC; // retail 82DE43EC
extern cGlobalSystem* g_pGlobalSystem_82DE43F0; // retail 82DE43F0
extern cGlobalSystem* g_pGlobalSystem_82DE43F4; // retail 82DE43F4
extern cGlobalSystem* g_pGlobalSystem_82DE43F8; // retail 82DE43F8
extern cGlobalSystem* g_pGlobalSystem_82DE43FC; // retail 82DE43FC
extern cGlobalSystem* g_pGlobalSystem_82DE4400; // retail 82DE4400
extern cGlobalSystem* g_pGlobalSystem_82DE4404; // retail 82DE4404
extern cGlobalSystem* g_pGlobalSystem_82DE4408; // retail 82DE4408
extern cGlobalSystem* g_pGlobalSystem_82DE440C; // retail 82DE440C
extern cGlobalSystem* g_pGlobalSystem_82DE4410; // retail 82DE4410
extern cGlobalSystem* g_pGlobalSystem_82DE4414; // retail 82DE4414
extern cGlobalSystem* g_pGlobalSystem_82DE4418; // retail 82DE4418
extern cGlobalSystem* g_pGlobalSystem_82DE441C; // retail 82DE441C
extern cGlobalSystem* g_pGlobalSystem_82DE4420; // retail 82DE4420
extern cGlobalSystem* g_pGlobalSystem_82DE4424; // retail 82DE4424
extern cGlobalSystem* g_pGlobalSystem_82DE4428; // retail 82DE4428
extern cGlobalSystem* g_pGlobalSystem_82DE442C; // retail 82DE442C
extern cGlobalSystem* g_pGlobalSystem_82DE4430; // retail 82DE4430
extern cGlobalSystem* g_pGlobalSystem_82DE4434; // retail 82DE4434
extern cGlobalSystem* g_pGlobalSystem_82DE4438; // retail 82DE4438
extern cGlobalSystem* g_pGlobalSystem_82DE443C; // retail 82DE443C
extern cGlobalSystem* g_pGlobalSystem_82DE4440; // retail 82DE4440
extern cGlobalSystem* g_pGlobalSystem_82DE4444; // retail 82DE4444
extern cGlobalSystem* g_pGlobalSystem_82DE4488; // retail 82DE4488

int ShutdownGlobal_823D0128(int nArg) // retail 823D0128
{
    if (g_pGlobalSystem_82DE2808 != 0)
    {
        g_pGlobalSystem_82DE2808->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE2808;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_823D01A8(int nArg) // retail 823D01A8
{
    if (g_pGlobalSystem_82DE280C != 0)
    {
        g_pGlobalSystem_82DE280C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE280C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_823D2408(int nArg) // retail 823D2408
{
    if (g_pGlobalSystem_82DE2810 != 0)
    {
        g_pGlobalSystem_82DE2810->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE2810;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_823D2A58(int nArg) // retail 823D2A58
{
    if (g_pGlobalSystem_82DE2814 != 0)
    {
        g_pGlobalSystem_82DE2814->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE2814;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_823D2AD8(int nArg) // retail 823D2AD8
{
    if (g_pGlobalSystem_82DE2818 != 0)
    {
        g_pGlobalSystem_82DE2818->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE2818;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_8259F6F8(int nArg) // retail 8259F6F8
{
    if (g_pGlobalSystem_82DE40CC != 0)
    {
        g_pGlobalSystem_82DE40CC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE40CC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_8259F800(int nArg) // retail 8259F800
{
    if (g_pGlobalSystem_82DE40D0 != 0)
    {
        g_pGlobalSystem_82DE40D0->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE40D0;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_8259F900(int nArg) // retail 8259F900
{
    if (g_pGlobalSystem_82DE40D4 != 0)
    {
        g_pGlobalSystem_82DE40D4->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE40D4;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_8259FA00(int nArg) // retail 8259FA00
{
    if (g_pGlobalSystem_82DE40D8 != 0)
    {
        g_pGlobalSystem_82DE40D8->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE40D8;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_8259FB00(int nArg) // retail 8259FB00
{
    if (g_pGlobalSystem_82DE40DC != 0)
    {
        g_pGlobalSystem_82DE40DC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE40DC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825A6AE8(int nArg) // retail 825A6AE8
{
    if (g_pGlobalSystem_82DE422C != 0)
    {
        g_pGlobalSystem_82DE422C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE422C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825A6B68(int nArg) // retail 825A6B68
{
    if (g_pGlobalSystem_82DE4230 != 0)
    {
        g_pGlobalSystem_82DE4230->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4230;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825A6BE8(int nArg) // retail 825A6BE8
{
    if (g_pGlobalSystem_82DE4234 != 0)
    {
        g_pGlobalSystem_82DE4234->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4234;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825A6C68(int nArg) // retail 825A6C68
{
    if (g_pGlobalSystem_82DE4238 != 0)
    {
        g_pGlobalSystem_82DE4238->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4238;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825A6CE8(int nArg) // retail 825A6CE8
{
    if (g_pGlobalSystem_82DE423C != 0)
    {
        g_pGlobalSystem_82DE423C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE423C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825A6D68(int nArg) // retail 825A6D68
{
    if (g_pGlobalSystem_82DE4240 != 0)
    {
        g_pGlobalSystem_82DE4240->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4240;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825A6DE8(int nArg) // retail 825A6DE8
{
    if (g_pGlobalSystem_82DE4244 != 0)
    {
        g_pGlobalSystem_82DE4244->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4244;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825A6E68(int nArg) // retail 825A6E68
{
    if (g_pGlobalSystem_82DE4248 != 0)
    {
        g_pGlobalSystem_82DE4248->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4248;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825A6EE8(int nArg) // retail 825A6EE8
{
    if (g_pGlobalSystem_82DE424C != 0)
    {
        g_pGlobalSystem_82DE424C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE424C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825A6F68(int nArg) // retail 825A6F68
{
    if (g_pGlobalSystem_82DE4250 != 0)
    {
        g_pGlobalSystem_82DE4250->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4250;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825AC090(int nArg) // retail 825AC090
{
    if (g_pGlobalSystem_82DE418C != 0)
    {
        g_pGlobalSystem_82DE418C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE418C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825AC190(int nArg) // retail 825AC190
{
    if (g_pGlobalSystem_82DE4194 != 0)
    {
        g_pGlobalSystem_82DE4194->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4194;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825AE1F8(int nArg) // retail 825AE1F8
{
    if (g_pGlobalSystem_82DE4204 != 0)
    {
        g_pGlobalSystem_82DE4204->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4204;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825B0918(int nArg) // retail 825B0918
{
    if (g_pGlobalSystem_82DE4254 != 0)
    {
        g_pGlobalSystem_82DE4254->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4254;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825B0BC0(int nArg) // retail 825B0BC0
{
    if (g_pGlobalSystem_82DE4258 != 0)
    {
        g_pGlobalSystem_82DE4258->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4258;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825B2590(int nArg) // retail 825B2590
{
    if (g_pGlobalSystem_82DE4288 != 0)
    {
        g_pGlobalSystem_82DE4288->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4288;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825B4BB0(int nArg) // retail 825B4BB0
{
    if (g_pGlobalSystem_82DE4290 != 0)
    {
        g_pGlobalSystem_82DE4290->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4290;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825B4CB0(int nArg) // retail 825B4CB0
{
    if (g_pGlobalSystem_82DE4294 != 0)
    {
        g_pGlobalSystem_82DE4294->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4294;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825B8830(int nArg) // retail 825B8830
{
    if (g_pGlobalSystem_82DE42A4 != 0)
    {
        g_pGlobalSystem_82DE42A4->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42A4;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BD7D8(int nArg) // retail 825BD7D8
{
    if (g_pGlobalSystem_82DE42B0 != 0)
    {
        g_pGlobalSystem_82DE42B0->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42B0;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BD970(int nArg) // retail 825BD970
{
    if (g_pGlobalSystem_82DE42B4 != 0)
    {
        g_pGlobalSystem_82DE42B4->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42B4;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BDB08(int nArg) // retail 825BDB08
{
    if (g_pGlobalSystem_82DE42EC != 0)
    {
        g_pGlobalSystem_82DE42EC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42EC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BDC20(int nArg) // retail 825BDC20
{
    if (g_pGlobalSystem_82DE42F0 != 0)
    {
        g_pGlobalSystem_82DE42F0->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42F0;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BDD38(int nArg) // retail 825BDD38
{
    if (g_pGlobalSystem_82DE42B8 != 0)
    {
        g_pGlobalSystem_82DE42B8->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42B8;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BDFB0(int nArg) // retail 825BDFB0
{
    if (g_pGlobalSystem_82DE42BC != 0)
    {
        g_pGlobalSystem_82DE42BC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42BC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BE260(int nArg) // retail 825BE260
{
    if (g_pGlobalSystem_82DE42C0 != 0)
    {
        g_pGlobalSystem_82DE42C0->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42C0;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BE408(int nArg) // retail 825BE408
{
    if (g_pGlobalSystem_82DE42C4 != 0)
    {
        g_pGlobalSystem_82DE42C4->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42C4;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BE580(int nArg) // retail 825BE580
{
    if (g_pGlobalSystem_82DE42C8 != 0)
    {
        g_pGlobalSystem_82DE42C8->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42C8;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BE6F8(int nArg) // retail 825BE6F8
{
    if (g_pGlobalSystem_82DE42CC != 0)
    {
        g_pGlobalSystem_82DE42CC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42CC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BEAE0(int nArg) // retail 825BEAE0
{
    if (g_pGlobalSystem_82DE42D0 != 0)
    {
        g_pGlobalSystem_82DE42D0->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42D0;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BEBE0(int nArg) // retail 825BEBE0
{
    if (g_pGlobalSystem_82DE42D4 != 0)
    {
        g_pGlobalSystem_82DE42D4->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42D4;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BECE0(int nArg) // retail 825BECE0
{
    if (g_pGlobalSystem_82DE42D8 != 0)
    {
        g_pGlobalSystem_82DE42D8->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42D8;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BEDE0(int nArg) // retail 825BEDE0
{
    if (g_pGlobalSystem_82DE42DC != 0)
    {
        g_pGlobalSystem_82DE42DC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42DC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BEEE0(int nArg) // retail 825BEEE0
{
    if (g_pGlobalSystem_82DE42E0 != 0)
    {
        g_pGlobalSystem_82DE42E0->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42E0;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BEFE0(int nArg) // retail 825BEFE0
{
    if (g_pGlobalSystem_82DE42E4 != 0)
    {
        g_pGlobalSystem_82DE42E4->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42E4;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825BF0E0(int nArg) // retail 825BF0E0
{
    if (g_pGlobalSystem_82DE42E8 != 0)
    {
        g_pGlobalSystem_82DE42E8->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42E8;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825CC3C0(int nArg) // retail 825CC3C0
{
    if (g_pGlobalSystem_82DE42FC != 0)
    {
        g_pGlobalSystem_82DE42FC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE42FC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825CC4C0(int nArg) // retail 825CC4C0
{
    if (g_pGlobalSystem_82DE4310 != 0)
    {
        g_pGlobalSystem_82DE4310->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4310;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825CC5C0(int nArg) // retail 825CC5C0
{
    if (g_pGlobalSystem_82DE4314 != 0)
    {
        g_pGlobalSystem_82DE4314->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4314;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825CC6C0(int nArg) // retail 825CC6C0
{
    if (g_pGlobalSystem_82DE4320 != 0)
    {
        g_pGlobalSystem_82DE4320->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4320;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825CC7C0(int nArg) // retail 825CC7C0
{
    if (g_pGlobalSystem_82DE4324 != 0)
    {
        g_pGlobalSystem_82DE4324->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4324;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825CC8C0(int nArg) // retail 825CC8C0
{
    if (g_pGlobalSystem_82DE4328 != 0)
    {
        g_pGlobalSystem_82DE4328->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4328;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825CC9C0(int nArg) // retail 825CC9C0
{
    if (g_pGlobalSystem_82DE432C != 0)
    {
        g_pGlobalSystem_82DE432C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE432C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825CCAC0(int nArg) // retail 825CCAC0
{
    if (g_pGlobalSystem_82DE4330 != 0)
    {
        g_pGlobalSystem_82DE4330->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4330;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825CCBC0(int nArg) // retail 825CCBC0
{
    if (g_pGlobalSystem_82DE4334 != 0)
    {
        g_pGlobalSystem_82DE4334->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4334;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825D6EA8(int nArg) // retail 825D6EA8
{
    if (g_pGlobalSystem_82DE4348 != 0)
    {
        g_pGlobalSystem_82DE4348->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4348;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825D6FA8(int nArg) // retail 825D6FA8
{
    if (g_pGlobalSystem_82DE434C != 0)
    {
        g_pGlobalSystem_82DE434C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE434C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825D70A8(int nArg) // retail 825D70A8
{
    if (g_pGlobalSystem_82DE4350 != 0)
    {
        g_pGlobalSystem_82DE4350->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4350;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825D71A8(int nArg) // retail 825D71A8
{
    if (g_pGlobalSystem_82DE4354 != 0)
    {
        g_pGlobalSystem_82DE4354->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4354;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825D72A8(int nArg) // retail 825D72A8
{
    if (g_pGlobalSystem_82DE4358 != 0)
    {
        g_pGlobalSystem_82DE4358->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4358;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825D73A8(int nArg) // retail 825D73A8
{
    if (g_pGlobalSystem_82DE435C != 0)
    {
        g_pGlobalSystem_82DE435C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE435C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DB0E0(int nArg) // retail 825DB0E0
{
    if (g_pGlobalSystem_82DE4360 != 0)
    {
        g_pGlobalSystem_82DE4360->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4360;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DB1E0(int nArg) // retail 825DB1E0
{
    if (g_pGlobalSystem_82DE4364 != 0)
    {
        g_pGlobalSystem_82DE4364->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4364;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DB2E0(int nArg) // retail 825DB2E0
{
    if (g_pGlobalSystem_82DE4368 != 0)
    {
        g_pGlobalSystem_82DE4368->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4368;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DD6D0(int nArg) // retail 825DD6D0
{
    if (g_pGlobalSystem_82DE439C != 0)
    {
        g_pGlobalSystem_82DE439C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE439C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DD7D0(int nArg) // retail 825DD7D0
{
    if (g_pGlobalSystem_82DE43A0 != 0)
    {
        g_pGlobalSystem_82DE43A0->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43A0;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DD8D0(int nArg) // retail 825DD8D0
{
    if (g_pGlobalSystem_82DE43A4 != 0)
    {
        g_pGlobalSystem_82DE43A4->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43A4;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DD9D0(int nArg) // retail 825DD9D0
{
    if (g_pGlobalSystem_82DE43A8 != 0)
    {
        g_pGlobalSystem_82DE43A8->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43A8;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DDAD0(int nArg) // retail 825DDAD0
{
    if (g_pGlobalSystem_82DE43AC != 0)
    {
        g_pGlobalSystem_82DE43AC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43AC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DDBD0(int nArg) // retail 825DDBD0
{
    if (g_pGlobalSystem_82DE43B0 != 0)
    {
        g_pGlobalSystem_82DE43B0->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43B0;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DDCD0(int nArg) // retail 825DDCD0
{
    if (g_pGlobalSystem_82DE43B4 != 0)
    {
        g_pGlobalSystem_82DE43B4->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43B4;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DDDD0(int nArg) // retail 825DDDD0
{
    if (g_pGlobalSystem_82DE43B8 != 0)
    {
        g_pGlobalSystem_82DE43B8->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43B8;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DDED0(int nArg) // retail 825DDED0
{
    if (g_pGlobalSystem_82DE43BC != 0)
    {
        g_pGlobalSystem_82DE43BC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43BC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DDFD0(int nArg) // retail 825DDFD0
{
    if (g_pGlobalSystem_82DE43C0 != 0)
    {
        g_pGlobalSystem_82DE43C0->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43C0;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DE0D0(int nArg) // retail 825DE0D0
{
    if (g_pGlobalSystem_82DE43C4 != 0)
    {
        g_pGlobalSystem_82DE43C4->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43C4;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DE1D0(int nArg) // retail 825DE1D0
{
    if (g_pGlobalSystem_82DE43C8 != 0)
    {
        g_pGlobalSystem_82DE43C8->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43C8;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DE2D0(int nArg) // retail 825DE2D0
{
    if (g_pGlobalSystem_82DE43CC != 0)
    {
        g_pGlobalSystem_82DE43CC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43CC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DE3D0(int nArg) // retail 825DE3D0
{
    if (g_pGlobalSystem_82DE43D0 != 0)
    {
        g_pGlobalSystem_82DE43D0->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43D0;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DE4D0(int nArg) // retail 825DE4D0
{
    if (g_pGlobalSystem_82DE43D4 != 0)
    {
        g_pGlobalSystem_82DE43D4->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43D4;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DE5D0(int nArg) // retail 825DE5D0
{
    if (g_pGlobalSystem_82DE43D8 != 0)
    {
        g_pGlobalSystem_82DE43D8->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43D8;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DE6D0(int nArg) // retail 825DE6D0
{
    if (g_pGlobalSystem_82DE43DC != 0)
    {
        g_pGlobalSystem_82DE43DC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43DC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DE7D0(int nArg) // retail 825DE7D0
{
    if (g_pGlobalSystem_82DE43E0 != 0)
    {
        g_pGlobalSystem_82DE43E0->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43E0;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DE8D0(int nArg) // retail 825DE8D0
{
    if (g_pGlobalSystem_82DE43E4 != 0)
    {
        g_pGlobalSystem_82DE43E4->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43E4;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DE9D0(int nArg) // retail 825DE9D0
{
    if (g_pGlobalSystem_82DE43E8 != 0)
    {
        g_pGlobalSystem_82DE43E8->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43E8;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DEAD0(int nArg) // retail 825DEAD0
{
    if (g_pGlobalSystem_82DE43EC != 0)
    {
        g_pGlobalSystem_82DE43EC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43EC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DEBD0(int nArg) // retail 825DEBD0
{
    if (g_pGlobalSystem_82DE43F0 != 0)
    {
        g_pGlobalSystem_82DE43F0->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43F0;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DECD0(int nArg) // retail 825DECD0
{
    if (g_pGlobalSystem_82DE43F4 != 0)
    {
        g_pGlobalSystem_82DE43F4->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43F4;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DEDD0(int nArg) // retail 825DEDD0
{
    if (g_pGlobalSystem_82DE43F8 != 0)
    {
        g_pGlobalSystem_82DE43F8->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43F8;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DEED0(int nArg) // retail 825DEED0
{
    if (g_pGlobalSystem_82DE43FC != 0)
    {
        g_pGlobalSystem_82DE43FC->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE43FC;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DEFD0(int nArg) // retail 825DEFD0
{
    if (g_pGlobalSystem_82DE4400 != 0)
    {
        g_pGlobalSystem_82DE4400->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4400;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DF0D0(int nArg) // retail 825DF0D0
{
    if (g_pGlobalSystem_82DE4404 != 0)
    {
        g_pGlobalSystem_82DE4404->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4404;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DF1D0(int nArg) // retail 825DF1D0
{
    if (g_pGlobalSystem_82DE4408 != 0)
    {
        g_pGlobalSystem_82DE4408->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4408;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DF2D0(int nArg) // retail 825DF2D0
{
    if (g_pGlobalSystem_82DE440C != 0)
    {
        g_pGlobalSystem_82DE440C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE440C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DF3D0(int nArg) // retail 825DF3D0
{
    if (g_pGlobalSystem_82DE4410 != 0)
    {
        g_pGlobalSystem_82DE4410->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4410;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DF4D0(int nArg) // retail 825DF4D0
{
    if (g_pGlobalSystem_82DE4414 != 0)
    {
        g_pGlobalSystem_82DE4414->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4414;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DF5D0(int nArg) // retail 825DF5D0
{
    if (g_pGlobalSystem_82DE4418 != 0)
    {
        g_pGlobalSystem_82DE4418->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4418;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DF6D0(int nArg) // retail 825DF6D0
{
    if (g_pGlobalSystem_82DE441C != 0)
    {
        g_pGlobalSystem_82DE441C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE441C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DF7D0(int nArg) // retail 825DF7D0
{
    if (g_pGlobalSystem_82DE4420 != 0)
    {
        g_pGlobalSystem_82DE4420->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4420;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DF8D0(int nArg) // retail 825DF8D0
{
    if (g_pGlobalSystem_82DE4424 != 0)
    {
        g_pGlobalSystem_82DE4424->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4424;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DF9D0(int nArg) // retail 825DF9D0
{
    if (g_pGlobalSystem_82DE4428 != 0)
    {
        g_pGlobalSystem_82DE4428->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4428;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DFAD0(int nArg) // retail 825DFAD0
{
    if (g_pGlobalSystem_82DE442C != 0)
    {
        g_pGlobalSystem_82DE442C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE442C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DFBD0(int nArg) // retail 825DFBD0
{
    if (g_pGlobalSystem_82DE4430 != 0)
    {
        g_pGlobalSystem_82DE4430->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4430;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DFCD0(int nArg) // retail 825DFCD0
{
    if (g_pGlobalSystem_82DE4434 != 0)
    {
        g_pGlobalSystem_82DE4434->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4434;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DFDD0(int nArg) // retail 825DFDD0
{
    if (g_pGlobalSystem_82DE4438 != 0)
    {
        g_pGlobalSystem_82DE4438->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4438;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DFED0(int nArg) // retail 825DFED0
{
    if (g_pGlobalSystem_82DE443C != 0)
    {
        g_pGlobalSystem_82DE443C->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE443C;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825DFFD0(int nArg) // retail 825DFFD0
{
    if (g_pGlobalSystem_82DE4440 != 0)
    {
        g_pGlobalSystem_82DE4440->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4440;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825E00D0(int nArg) // retail 825E00D0
{
    if (g_pGlobalSystem_82DE4444 != 0)
    {
        g_pGlobalSystem_82DE4444->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4444;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}

int ShutdownGlobal_825F2C00(int nArg) // retail 825F2C00
{
    if (g_pGlobalSystem_82DE4488 != 0)
    {
        g_pGlobalSystem_82DE4488->Shutdown(nArg);
        cGlobalSystem* p = g_pGlobalSystem_82DE4488;
        StaticCall_82938818(p->m_pBlockA);
        StaticCall_829387E8(p->m_pBlockB);
        StaticCall_8293D600();
        StaticCall_8293EBD8();
    }
    return 1;
}
