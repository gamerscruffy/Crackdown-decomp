// Allocate + construct factories for AI node objects built on the shared base ctor 82185AD0.
// PROVISIONAL names: node class names are not evidenced in retail strings.
extern void* sub_82185520(unsigned int nSize); // retail 82185520 (pool allocate)
extern void* AiNodeBaseCtor_82185AD0(void* pThis, void* a, void* b, void* c); // retail 82185AD0
extern char g_Data_8207B3B4[]; // retail 8207B3B4 vtable
extern char g_Data_8207C7AC[]; // retail 8207C7AC vtable
extern char g_Data_8207C7E4[]; // retail 8207C7E4 vtable
extern char g_Data_8207B3EC[]; // retail 8207B3EC vtable
extern char g_Data_8207B508[]; // retail 8207B508 vtable
extern char g_Data_8207B578[]; // retail 8207B578 vtable
extern char g_Data_8207B55C[]; // retail 8207B55C vtable
extern char g_Data_8207B540[]; // retail 8207B540 vtable

extern void* AiNodeSmallCtor_82A1CF58(void* pThis, void* a); // retail 82A1CF58

extern void* AiNodeCtor_82A44948(void* pThis); // retail 82A44948
extern void* AiNodeCtor_82A20960(void* pThis); // retail 82A20960
extern char g_Data_8207C4E0[]; // retail 8207C4E0 vtable
extern char g_Data_8207B5C8[]; // retail 8207B5C8 vtable

extern void* AiNodeCtor_82A17568(void* pThis); // retail 82A17568
extern void* AiNodeCtor_82A19DE8(void* pThis, void* a, void* b); // retail 82A19DE8
extern char g_Data_8207B594[]; // retail 8207B594 vtable
extern char g_Data_8207C648[]; // retail 8207C648 vtable

struct cAiNodeBase
{
    void** vtbl;
    char m_Unknown04[0xD0];
    char m_Flag;
};

// retail 821649E8
void* CreateAiNode_821649E8(void* a, void* b, void* c)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xD8);
    if (p)
    {
    AiNodeBaseCtor_82185AD0(p, a, b, c);
    p->m_Flag = 1;
    p->vtbl = (void**)g_Data_8207C7AC;
    return p;
    }
    return 0;
}

// retail 82165328
void* CreateAiNode_82165328(void* a, void* b, void* c)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xD8);
    if (p)
    {
    AiNodeBaseCtor_82185AD0(p, a, b, c);
    p->m_Flag = 1;
    p->vtbl = (void**)g_Data_8207B3B4;
    return p;
    }
    return 0;
}

// retail 82165390
void* CreateAiNode_82165390(void* a, void* b, void* c)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xD8);
    if (p)
    {
    AiNodeBaseCtor_82185AD0(p, a, b, c);
    p->m_Flag = 1;
    p->vtbl = (void**)g_Data_8207C7E4;
    return p;
    }
    return 0;
}

// retail 821653F8
void* CreateAiNode_821653F8(void* a, void* b, void* c)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xD4);
    if (p)
    {
        AiNodeBaseCtor_82185AD0(p, a, b, c);
        p->vtbl = (void**)g_Data_8207B3EC;
        return p;
    }
    return 0;
}

// retail 82165538
void* CreateAiNode_82165538(void* a, void* b, void* c)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xD4);
    if (p)
    {
        AiNodeBaseCtor_82185AD0(p, a, b, c);
        p->vtbl = (void**)g_Data_8207B508;
        return p;
    }
    return 0;
}

// retail 82165790
void* CreateAiNode_82165790(void* a)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xC);
    if (p)
    {
        AiNodeSmallCtor_82A1CF58(p, a);
        p->vtbl = (void**)g_Data_8207B540;
        return p;
    }
    return 0;
}

// retail 821659A0
void* CreateAiNode_821659A0(void* a)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(8);
    if (p)
    {
        AiNodeSmallCtor_82A1CF58(p, a);
        p->vtbl = (void**)g_Data_8207B55C;
        return p;
    }
    return 0;
}

// retail 82165B98
void* CreateAiNode_82165B98(void* a)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(8);
    if (p)
    {
        AiNodeSmallCtor_82A1CF58(p, a);
        p->vtbl = (void**)g_Data_8207B578;
        return p;
    }
    return 0;
}

// retail 8216A698
void* CreateAiNode_8216A698()
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0x58);
    if (p)
    {
        AiNodeCtor_82A44948(p);
        p->vtbl = (void**)g_Data_8207C4E0;
        return p;
    }
    return 0;
}

// retail 8216A788
void* CreateAiNode_8216A788()
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0x24);
    if (p)
    {
        AiNodeCtor_82A20960(p);
        p->vtbl = (void**)g_Data_8207B5C8;
        return p;
    }
    return 0;
}

// retail 82162168
void* CreateAiNode_82162168(void* a, void* b)
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0x70);
    if (p)
    {
        AiNodeCtor_82A19DE8(p, a, b);
        *(int*)((char*)p + 0x6C) = 0;
        p->vtbl = (void**)g_Data_8207C648;
        return p;
    }
    return 0;
}

// retail 82165D00
void* CreateAiNode_82165D00()
{
    cAiNodeBase* p = (cAiNodeBase*)sub_82185520(0xCC);
    if (p)
    {
        AiNodeCtor_82A17568(p);
        p->vtbl = (void**)g_Data_8207B594;
        return p;
    }
    return 0;
}
