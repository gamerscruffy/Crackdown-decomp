// z:\rtw\depts\prog\libraries\shared\rpg\RPGGlobals.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "RPGGlobals.h"

// retail 82B35E98: static initialiser registering the class with the RWS class factory (object 830B8BD9).
RWS_REGISTERCLASS(cRPGGlobalsInterface, 0x18);

// PROVISIONAL names: RPG tuning globals filled by HandleAttributes.
extern unsigned int g_DAT_82c633b4;
extern unsigned int g_DAT_82c633b8;
extern unsigned int g_DAT_82c633bc;
extern unsigned int g_DAT_82c633c4;
extern unsigned int g_DAT_82c633c8;
extern unsigned int g_DAT_82c633cc;
extern unsigned int g_DAT_82c633d0;
extern unsigned int g_DAT_82c633d4;
extern unsigned int g_DAT_82c633d8;
extern unsigned int g_DAT_82c633e4;
extern unsigned int g_DAT_82c633e8;
extern unsigned int g_DAT_82c633ec;
extern unsigned int g_DAT_82c633f0;
extern unsigned int g_DAT_82c633f4;
extern unsigned int g_DAT_82c633f8;
extern float g_DAT_82c63404;
extern float g_DAT_82c63408;
extern float g_DAT_82c6340c;
extern float g_DAT_82c63410;
extern float g_DAT_82c63414;
extern float g_DAT_82c63418;
extern unsigned int g_DAT_82c63420;
extern unsigned int g_DAT_82c63424;
extern unsigned int g_DAT_82c63428;
extern unsigned int g_DAT_82c6342c;
extern unsigned int g_DAT_82c63430;
extern unsigned int g_DAT_82c63434;
extern unsigned int g_DAT_82c63438;
extern unsigned int g_DAT_82c6343c;
extern unsigned int g_DAT_82c63440;
extern unsigned int g_DAT_82c63444;
extern unsigned int g_DAT_82c63448;
extern unsigned int g_DAT_82c6344c;
extern unsigned int g_DAT_82c63450;
extern unsigned int g_DAT_82c63454;
extern unsigned int g_DAT_82c63458;
extern unsigned int g_DAT_82c6345c;
extern unsigned int g_DAT_82c63460;
extern unsigned int g_DAT_82c63464;
extern unsigned int g_DAT_82c63468;
extern unsigned int g_DAT_82c6346c;
extern unsigned int g_DAT_82c63470;
extern unsigned int g_DAT_82c63474;
extern unsigned int g_DAT_82c63478;
extern unsigned int g_DAT_82c6347c;
extern unsigned int g_DAT_82c63480;
extern unsigned int g_DAT_82c63484;
extern int g_DAT_82c6348c;
extern unsigned int g_DAT_82c63490;
extern int g_DAT_82c63494;

// retail 825449B8: each attribute type stores one value into a global.
void cRPGGlobalsInterface::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor; cursor.m_pEntry = &attr; cursor.m_pTag = "cRPGGlobalsInterface"; cursor.Step(0);
    while (!cursor.IsFinished())
    {
        const void* d = &cursor.m_pEntry->m_Data;
        switch (cursor.m_pEntry->m_nType)
        {
        case 0: g_DAT_82c63420 = SwapU32(d); break;
        case 1: g_DAT_82c63490 = SwapU32(d); break;
        case 2: g_DAT_82c63424 = SwapU32(d); break;
        case 3: g_DAT_82c6348c = (int)(SwapFloat(d) * 1000.0f); break;
        case 4: g_DAT_82c633b4 = SwapU32(d); break;
        case 5: g_DAT_82c633b8 = SwapU32(d); break;
        case 6: g_DAT_82c633bc = SwapU32(d); break;
        case 7: g_DAT_82c633c4 = SwapU32(d); break;
        case 8: g_DAT_82c633e4 = SwapU32(d); break;
        case 9: g_DAT_82c63404 = (float)((double)SwapFloat(d) * 0.009999999776482582); break;
        case 10: g_DAT_82c633c8 = SwapU32(d); break;
        case 11: g_DAT_82c633e8 = SwapU32(d); break;
        case 12: g_DAT_82c63408 = (float)((double)SwapFloat(d) * 0.009999999776482582); break;
        case 13: g_DAT_82c633cc = SwapU32(d); break;
        case 14: g_DAT_82c633ec = SwapU32(d); break;
        case 15: g_DAT_82c6340c = (float)((double)SwapFloat(d) * 0.009999999776482582); break;
        case 16: g_DAT_82c633d0 = SwapU32(d); break;
        case 17: g_DAT_82c633f0 = SwapU32(d); break;
        case 18: g_DAT_82c63410 = (float)((double)SwapFloat(d) * 0.009999999776482582); break;
        case 19: g_DAT_82c633d4 = SwapU32(d); break;
        case 20: g_DAT_82c633f4 = SwapU32(d); break;
        case 21: g_DAT_82c63414 = (float)((double)SwapFloat(d) * 0.009999999776482582); break;
        case 22: g_DAT_82c633d8 = SwapU32(d); break;
        case 23: g_DAT_82c633f8 = SwapU32(d); break;
        case 24: g_DAT_82c63418 = (float)((double)SwapFloat(d) * 0.009999999776482582); break;
        case 25: g_DAT_82c63428 = SwapU32(d) + 1; break;
        case 26: g_DAT_82c6342c = SwapU32(d) + 1; break;
        case 27: g_DAT_82c63430 = SwapU32(d) + 1; break;
        case 28: g_DAT_82c63434 = SwapU32(d) + 1; break;
        case 29: g_DAT_82c63438 = SwapU32(d) + 1; break;
        case 30: g_DAT_82c6343c = SwapU32(d) + 1; break;
        case 31: g_DAT_82c63444 = SwapU32(d) + 1; break;
        case 32: g_DAT_82c63448 = SwapU32(d) + 1; g_DAT_82c63440 = SwapU32(d) + 1; break;
        case 33: g_DAT_82c6344c = SwapU32(d) + 1; break;
        case 34: g_DAT_82c63450 = SwapU32(d) + 1; break;
        case 35: g_DAT_82c63454 = SwapU32(d) + 1; break;
        case 36: g_DAT_82c63458 = SwapU32(d) + 1; break;
        case 37: g_DAT_82c6345c = SwapU32(d) + 1; break;
        case 38: g_DAT_82c63460 = SwapU32(d) + 1; break;
        case 39: g_DAT_82c63464 = SwapU32(d) + 1; break;
        case 40: g_DAT_82c63468 = SwapU32(d) + 1; break;
        case 41: g_DAT_82c6346c = SwapU32(d) + 1; break;
        case 42: g_DAT_82c63470 = SwapU32(d) + 1; break;
        case 43: g_DAT_82c63484 = SwapU32(d) + 1; break;
        case 44: g_DAT_82c63474 = SwapU32(d) + 1; break;
        case 45: g_DAT_82c63478 = SwapU32(d) + 1; break;
        case 46: g_DAT_82c6347c = SwapU32(d) + 1; break;
        case 47: g_DAT_82c63480 = SwapU32(d) + 1; break;
        case 48: g_DAT_82c63494 = (int)((double)SwapFloat(d) * 1000.0); break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}
