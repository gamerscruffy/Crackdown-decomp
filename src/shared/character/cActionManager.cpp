// cActionManager (character/cActionManager.cpp). Class not modeled; raw offsets.
#include "character/cActionMsg.h"
#include "character/cCharacterInterface.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/cGameBase.h"
#include "fundamental/cRegisteredClass.h"

extern sActionMsg Glob_82BAE87C;
extern Fun_Runtime::cClass* g_pClass_cDynamicBody; // retail 83098230 (cDynamicBody.cpp)
extern char Glob_82089DA8[];
extern int g_n82DE2708;   // retail 82DE2708
extern void cActionManager_ReleaseHandlersB_822DB8B8(char* pThis);   // retail 822DB8B8, defined below
extern int Glob_8306BC78;   // retail 8306BC78
extern float g_afUnknown82BAE734[];
extern const float Glob_8306F480[];
extern void sub_822D9D30(char* pThis, const float* pA, const float* pB, float fValue);   // retail 822D9D30, declared only
extern void sub_822D9730(char* pThis);   // retail 822D9730, declared only
extern void sub_822D9980(char* pThis);   // retail 822D9980, declared only
extern const float Glob_820722DC;
extern const char Glob_82089DB4[];
extern const float Glob_820722CC;
extern void sub_8298B220(void* pElem);   // retail 8298B220, declared only

struct sActionHandlerSlot
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void OnMessage(sActionMsg* pMsg); // +0x34
};

// retail 822D11C0 - PROVISIONAL name: for each element of (*this)->+0x18's list, runs 8298B220 then its +0x50 object's virtual 0x5C with nArg.
void cActionManager_VisitElements_822D11C0(char** pThis, int nArg)
{
    char* pList = *(char**)((char*)*pThis + 0x18);
    if (pList) {
        int n = *(int*)(*(char**)(pList + 0x20) + 0xC);
        if (n > 0) {
            int i = 0;
            int nOff = 0;
            do {
                char* pElem = *(char**)(*(char**)(pList + 0x8) + nOff);
                sub_8298B220(pElem);
                char* pSub = *(char**)(pElem + 0x50);
                ((void(*)(void*, int))(*(void***)pSub)[0x5C / 4])(pSub, nArg);
                pList = *(char**)((char*)*pThis + 0x18);
                i++;
                nOff += 4;
            } while (i < *(int*)(*(char**)(pList + 0x20) + 0xC));
        }
    }
}

// retail 822D40B0 - PROVISIONAL name: pass nArg to virtual 0x438 of each held item (+0x470 flag 0x80, +0x474 flag 0x40) and, when the +0x1A4 object is active (+0x121 bit 5),
// store it in the byte table of its +0x170 block and set bit 1 of that block's +0x6B8.
void cActionManager_SetHeldItemsState_822D40B0(char* pThis, int nArg)
{
    char* pLinked = ((*(unsigned char*)(pThis + 0x121) & 0x20) != 0) ? *(char**)(pThis + 0x1A4) : 0;
    char* pItemA = *(char**)(pThis + 0x470);
    char* pItemB = *(char**)(pThis + 0x474);
    if (pItemA != 0 && (*(unsigned char*)(pThis + 0x120) & 0x80) != 0)
        ((void(*)(void*, int))(*(void***)pItemA)[0x438 / 4])(pItemA, nArg);
    if (pItemB != 0 && (*(unsigned char*)(pThis + 0x120) & 0x40) != 0)
        ((void(*)(void*, int))(*(void***)pItemB)[0x438 / 4])(pItemB, nArg);
    if (pLinked != 0)
    {
        char* pBlock = *(char**)(pLinked + 0x170);
        pBlock[(g_n82DE2708 + 1) * 0x340] = (char)nArg;
        *(unsigned int*)(pBlock + 0x6B8) |= 2;
    }
}

// retail 822D67C0 - PROVISIONAL name: notify the handler in slot (nKind + 7); a flagged message is then repeated as kind 2.
void cActionManager_SendMessage_822D67C0(char* pThis, sActionMsg* pMsg, int nKind)
{
    sActionHandlerSlot* pHandler = ((sActionHandlerSlot**)pThis)[nKind + 7];
    if (pHandler)
        pHandler->OnMessage(pMsg);
    if (pMsg->m_bStatus == 0 || (pMsg->m_b0B & 0x80) || pMsg->m_b08 == 2)
        return;
    sActionMsg msg;
    msg.m_pType = Glob_82089DA8;
    msg.m_f14 = 0.0f;
    msg.m_b0B &= 0x1f;
    msg.m_b08 = 2;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_n0C = 1;
    msg.m_b10 = 1;
    cActionManager_SendMessage_822D67C0(pThis, &msg, 2);
}

// retail 822D68A8 - PROVISIONAL name: offers the message to each handler (count at +0xA6, handlers at +0x70, kinds at +0xBC) whose kind matches the message's
// byte +8, stopping once the status is cleared; an unhandled status-1 kind-1 message re-activates the states.
void cActionManager_DispatchMsg_822D68A8(char* pThis, sActionMsg* pMsg)
{
    unsigned int i = 0;
    if (*(unsigned char*)(pThis + 0xA6) != 0)
    {
        int* pEntry = (int*)(pThis + 0x70);
        do
        {
            if (pEntry[0x13] == (int)pMsg->m_b08)
            {
                sActionHandlerSlot* pHandler = (sActionHandlerSlot*)pEntry[0];
                pHandler->OnMessage(pMsg);
                if (pMsg->m_bStatus == 0)
                    break;
            }
            ++i;
            ++pEntry;
        } while (i < *(unsigned char*)(pThis + 0xA6));
    }
    if (pMsg->m_bStatus != 0 && pMsg->m_b08 == 1 && pMsg->m_bStatus == 1)
    {
        cActionManager_ReleaseHandlersB_822DB8B8(pThis);
        *(unsigned char*)(pThis + 0x49F) = 1;
        *(unsigned short*)(pThis + 0x116) = 0xFFFF;
        pMsg->m_bStatus = 0;
    }
}

// retail 822D6C98 - PROVISIONAL name: clamps fT to [0,1], reads a value from virtual 0x16C of pObj and looks it up in the six-entry threshold table at
// (body+0x4D4)+0x348; returns the interpolation between the table's +0x318 and +0x330 entries (or g_afUnknown82BAE734[4] twice when above all thresholds).
float cActionManager_LerpByTable_822D6C98(char* pThis, int nUnused, char* pObj, float fT)
{
    float fOne = Glob_820722CC;
    float fZero = Glob_820722DC;
    float fClamp = fT;
    if (fT > fOne)
        fClamp = fOne;
    else if (fT < fZero)
        fClamp = fZero;
    float fVal = ((float(*)(void*))(*(void***)pObj)[0x16C / 4])(pObj);
    char* pTable = *(char**)(*(char**)(pThis + 0x104) + 0x4D4);
    float fLo = g_afUnknown82BAE734[4];
    float fHi = fLo;
    for (int i = 0; i < 6; ++i) {
        if (fVal <= *(float*)(pTable + 0x348 + i * 4)) {
            fLo = *(float*)(pTable + (i + 0xC6) * 4);
            fHi = *(float*)(pTable + (i + 0xCC) * 4);
            break;
        }
    }
    return (fHi - fLo) * fClamp + fLo;
}

// retail 822D7600 - PROVISIONAL name: fraction remaining of the carried cDynamicBody's capacity (820722CC when not carrying).
float cActionManager_GetCarryFraction_822D7600(char* pThis)
{
    float fFull = Glob_820722CC;
    if (*(unsigned char*)(pThis + 0x121) & 0x20) {
        char* pCarried = *(char**)(pThis + 0x1A4);
        if (pCarried && ((Fun_Runtime::cRegisteredClass*)(pCarried + 0x34))->IsA(*g_pClass_cDynamicBody)
            && ((int(*)(void*))(*(void***)pCarried)[0x36C / 4])(pCarried) != 2) {
            char* pBody = *(char**)(pThis + 0x104);
            char* pInfo = *(char**)(pBody + 0x4D4);
            float fMax = *(float*)(pInfo + 0x134) * *(float*)(pInfo + 0x124);
            float fCur = ((float(*)(void*))(*(void***)pCarried)[0x16C / 4])(pCarried);
            return (fMax - fCur) / fMax;
        }
    }
    return fFull;
}

// retail 822D8D28 - PROVISIONAL name: equips pItem when it passes the 8306BC78 class test.
void cActionManager_EquipItem_822D8D28(char* pThis, char* pItem)
{
    if (((unsigned char(*)(void*, int))(*(void***)(pItem + 0x34))[1])(pItem + 0x34, Glob_8306BC78)) {
        sub_822D9730(pThis);
        unsigned char b = *(unsigned char*)(pThis + 0x120);
        if ((b & 0x80) || (b & 0x40)) {
            char* pA = *(char**)(pThis + 0x470);
            char* pB = *(char**)(pThis + 0x474);
            *(unsigned char*)(pThis + 0x120) = b & 0x3F;
            if (pA)
                ((void(*)(void*, int))(*(void***)pA)[0x424 / 4])(pA, 2);
            if (pB)
                ((void(*)(void*, int))(*(void***)pB)[0x424 / 4])(pB, 2);
        }
        cActionManager_ReleaseHandlersB_822DB8B8(pThis);
        ((cEquipmentInventory*)(pThis + 0x1C0))->Unknown82357D38(pItem);
        *(unsigned char*)(pThis + 0x120) |= 0x10;
    }
}

// retail 822D8E00 - PROVISIONAL name: adds pItem to the inventory; on success retires the held-item objects and re-activates states.
bool cActionManager_AddItem_822D8E00(char* pThis, char* pItem, bool bFlag)
{
    char* pA = *(char**)(pThis + 0x470);
    char* pB = *(char**)(pThis + 0x474);
    if (!((cEquipmentInventory*)(pThis + 0x1C0))->Unknown823568B0(pItem))
        return false;
    ((void(*)(void*, int))(*(void***)pItem)[0x424 / 4])(pItem, 2);
    if (bFlag)
        *(unsigned char*)(pThis + 0x120) |= 0x10;
    sub_822D9730(pThis);
    unsigned char b = *(unsigned char*)(pThis + 0x120);
    if ((b & 0x80) || (b & 0x40)) {
        *(unsigned char*)(pThis + 0x120) = b & 0x3F;
        if (pA)
            ((void(*)(void*, int))(*(void***)pA)[0x424 / 4])(pA, 2);
        if (pB)
            ((void(*)(void*, int))(*(void***)pB)[0x424 / 4])(pB, 2);
        *(unsigned char*)(pThis + 0x120) |= 0x10;
    }
    cActionManager_ReleaseHandlersB_822DB8B8(pThis);
    return true;
}

// retail 822D8F00 - PROVISIONAL name: true when the body flag (+0x234E bit 6) is set and the object at +0x470 passes its sub-object query (+0x34, slot 1) and virtuals 0x4F8 and 0x4F0
bool cActionManager_IsHeldItemUsable_822D8F00(char* pThis)
{
    if ((*(unsigned char*)(*(char**)(pThis + 0x104) + 0x234E) & 0x40) == 0)
        return false;
    char* pObj = *(char**)(pThis + 0x470);
    if (pObj == 0)
        return false;
    char* pSub = pObj + 0x34;
    if (((char(*)(void*, int))(*(void***)pSub)[1])(pSub, Glob_8306BC78) == 0)
        return false;
    if (((char(*)(void*))(*(void***)pObj)[0x4F8 / 4])(pObj) == 0)
        return false;
    if (((char(*)(void*))(*(void***)pObj)[0x4F0 / 4])(pObj) == 0)
        return false;
    return true;
}

// retail 822D9088 - PROVISIONAL name: when pItem is the item held in slot +0x470 (flag 0x80) or +0x474 (flag 0x40) of +0x120, hand off to 822D9D30; otherwise detach it
// (virtual 0x424), clear its owner and tell the equipment inventory at +0x1C0.
void cActionManager_DropItem_822D9088(char* pThis, char* pItem)
{
    unsigned char bFlags = *(unsigned char*)(pThis + 0x120);
    if (((bFlags & 0x80) == 0 || pItem != *(char**)(pThis + 0x470)) &&
        ((bFlags & 0x40) == 0 || pItem != *(char**)(pThis + 0x474)))
    {
        ((void(*)(void*, int))(*(void***)pItem)[0x424 / 4])(pItem, 1);
        ((cNonGameBase*)pItem)->SetOwner(0);
        ((cEquipmentInventory*)(pThis + 0x1C0))->Unknown82356F38(pItem);
    }
    else
    {
        sub_822D9D30(pThis, Glob_8306F480, Glob_8306F480, g_afUnknown82BAE734[4]);
    }
}

// retail 822D9250 - PROVISIONAL name: sets the body's health to its +0x194 * +0x198 product (82BAE734+0x10 when zero), then runs its virtual 0x450 and 822D9730 / 822D9980.
// ORIGINAL BUG: the non-zero branch multiplies the product by 820722DC instead of using it directly.
void cActionManager_ResetBodyHealth_822D9250(char* pThis)
{
    cGameBase* pBody = *(cGameBase**)(pThis + 0x104);
    float fValue = *(float*)((char*)pBody + 0x198) * *(float*)((char*)pBody + 0x194);
    float fHealth = (fValue == Glob_820722DC) ? g_afUnknown82BAE734[4] : fValue * Glob_820722DC;
    pBody->SetHealth(fHealth);
    ((void(*)(void*))(*(void***)pBody)[0x450 / 4])(pBody);
    sub_822D9730(pThis);
    sub_822D9980(pThis);
}

// retail 822D9530 - PROVISIONAL name: send a kind-0xF message (type 82089DB4, status 8, flag bit 0x80) carrying the vector at 8306F480; true when it reports status 0.
bool cActionManager_SendKind15Msg_822D9530(char* pThis)
{
    struct sMsgF
    {
        const void* m_pType;
        unsigned m_n04;
        unsigned char m_b08, m_b09, m_bStatus, m_b0B;
        unsigned m_n0C;
        float m_f10, m_f14, m_f18, m_f1C;
        int m_n20;
        unsigned m_n24;
    } msg;
    msg.m_f10 = Glob_8306F480[0];
    msg.m_f14 = Glob_8306F480[1];
    msg.m_f18 = Glob_8306F480[2];
    msg.m_f1C = Glob_820722CC;
    msg.m_pType = Glob_82089DB4;
    msg.m_n20 = -1;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_n24 = 0;
    msg.m_b08 = 5;
    msg.m_bStatus = 8;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80;
    cActionManager_SendMessage_822D67C0(pThis, (sActionMsg*)&msg, 0xF);
    return msg.m_bStatus == 0;
}

extern float g_f82071E28; // retail 82071E28
extern const char Glob_8208B0FC[];

// retail 822D95D8 - PROVISIONAL name: when the float at +0x534 of the body (+0x104) exceeds g_f82071E28 sends a kind-5 message (id 7, status 4, flag 0x40),
// otherwise a kind-2 message (id 2, status 1, value 4).
void cActionManager_SendBodyStateMsg_822D95D8(char* pThis)
{
    if (*(float*)(*(char**)(pThis + 0x104) + 0x534) > g_f82071E28) {
        sActionMsg msg;
        msg.m_pType = Glob_8208B0FC;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b08 = 7;
        msg.m_bStatus = 4;
        msg.m_b0B = (msg.m_b0B & 0x1F) | 0x40;
        cActionManager_SendMessage_822D67C0(pThis, &msg, 5);
    } else {
        sActionMsg msg;
        msg.m_pType = Glob_82089DA8;
        msg.m_f14 = Glob_820722DC;
        msg.m_b0B &= 0x1f;
        msg.m_b08 = 2;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_bStatus = 1;
        msg.m_n0C = 4;
        msg.m_b10 = 1;
        cActionManager_SendMessage_822D67C0(pThis, &msg, 2);
    }
}

// retail 822D96B8 - PROVISIONAL name: send a kind-2 message (status 1, value 4) built on the stack.
void cActionManager_SendKind2Msg_822D96B8(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DA8;
    msg.m_f14 = Glob_820722DC;
    msg.m_b0B &= 0x1f;
    msg.m_b08 = 2;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_n0C = 4;
    msg.m_b10 = 1;
    cActionManager_SendMessage_822D67C0(pThis, &msg, 2);
}

// retail 822DB220 - PROVISIONAL name: calls 8298B220 on every pointer in the array at (this+0x54)+0x34.
void cActionManager_ForEachSubItem_822DB220(char* pThis)
{
    char* pData = *(char**)(pThis + 0x54);
    if (pData) {
        char* pArr = pData + 0x34;
        void** it = *(void***)pArr;
        while (it < *(void***)pArr + *(unsigned int*)(pArr + 4)) {
            sub_8298B220(*it);
            it++;
        }
    }
}

// retail 822DB5C8 - PROVISIONAL name: if pObj is a cDynamicBody, passes its virtual 0x2C0 result and body +0x744 to the body's virtual 0x434.
void cActionManager_NotifyDynamicBody_822DB5C8(char* pThis, char* pObj)
{
    if (pObj && ((Fun_Runtime::cRegisteredClass*)(pObj + 0x34))->IsA(*g_pClass_cDynamicBody)) {
        int nLow = *(int*)(*(char**)(pThis + 0x104) + 0x744);
        int nHigh = ((int(*)(void*))(*(void***)pObj)[0x2C0 / 4])(pObj);
        char* pBody = *(char**)(pThis + 0x104);
        ((void(*)(void*, int, int))(*(void***)pBody)[0x434 / 4])(pBody, (nHigh << 16) | nLow, 1);
        *(unsigned char*)(pThis + 0x122) |= 0x40;
    }
}

// retail 822DB7E8 - PROVISIONAL name: releases the object at +0xF4 (vtbl+0x10), then calls vtbl+0x10 on each of the 0x15 handlers at +0x1C
// that is active (+0x1A > 0 or +0x1C set) or has flag 0x40000000 set in +0x20.
void cActionManager_ReleaseHandlersA_822DB7E8(char* pThis)
{
    void* pHeld = *(void**)(pThis + 0xF4);
    if (pHeld) {
        ((void(*)(void*))(*(void***)pHeld)[0x10 / 4])(pHeld);
        *(void**)(pThis + 0xF4) = 0;
    }
    char** pp = (char**)(pThis + 0x1C);
    for (unsigned int n = 0x15; n != 0; n--, pp++) {
        char* p = *pp;
        if (p) {
            bool bActive = *(short*)(p + 0x1A) > 0 || *(void**)(p + 0x1C) != 0;
            if (bActive || (*(unsigned int*)(p + 0x20) & 0x40000000) != 0)
                ((void(*)(void*))(*(void***)p)[0x10 / 4])(p);
        }
    }
}

// retail 822DB8B8 - PROVISIONAL name: releases the object at +0xF8 (vtbl+0x10), then calls vtbl+0x10 on each of the (+0xA6) handlers at +0x70
// that is active or has flag 0x40000000 set.
void cActionManager_ReleaseHandlersB_822DB8B8(char* pThis)
{
    void* pHeld = *(void**)(pThis + 0xF8);
    if (pHeld) {
        ((void(*)(void*))(*(void***)pHeld)[0x10 / 4])(pHeld);
        *(void**)(pThis + 0xF8) = 0;
    }
    unsigned int i = 0;
    if (*(unsigned char*)(pThis + 0xA6) != 0) {
        char** pp = (char**)(pThis + 0x70);
        do {
            char* p = *pp;
            bool bActive = *(short*)(p + 0x1A) > 0 || *(void**)(p + 0x1C) != 0;
            if (bActive || (*(unsigned int*)(p + 0x20) & 0x40000000) != 0)
                ((void(*)(void*))(*(void***)p)[0x10 / 4])(p);
            i++;
            pp++;
        } while (i < *(unsigned char*)(pThis + 0xA6));
    }
}

// retail 822DB978 - PROVISIONAL name: offers a shared message to each handler at +0 until one reports status 0.
void cActionManager_OfferToHandlers_822DB978(char* pThis)
{
    unsigned int i = 0;
    if (*(unsigned char*)(pThis + 0xA4) != 0) {
        sActionHandlerSlot** pp = (sActionHandlerSlot**)pThis;
        do {
            (*pp)->OnMessage(&Glob_82BAE87C);
            if (Glob_82BAE87C.m_bStatus == 0)
                break;
            i++;
            pp++;
        } while (i < *(unsigned char*)(pThis + 0xA4));
    }
}

// Request record built on the stack by 822DBD88 / 822DBE70.
struct sBodyRequest822DBE70
{
    void* m_p00;
    int m_n04;
    int m_n08;
    int m_n0C;
    float m_f10;
    float m_f14;
    float m_f18;
    int m_n1C;
    unsigned char m_b20;
    char m_Unknown21[0x30 - 0x21];
};

// retail 822DBD88 - PROVISIONAL name: asks pTarget (virtuals 0x380/0x384) whether it accepts the request, then runs the body's virtual 0x374 or 0x378.
void cActionManager_TrySendBodyRequest_822DBD88(char* pThis, char* pTarget, int nArg1, int nArg2)
{
    sBodyRequest822DBE70 req;
    req.m_n04 = nArg1;
    req.m_n08 = nArg2;
    req.m_f10 = Glob_820722DC;
    req.m_f14 = Glob_820722DC;
    req.m_f18 = Glob_820722DC;
    req.m_p00 = 0;
    req.m_b20 = 0;
    char* pSub = *(char**)(pThis + 0x104) + 0x18;
    req.m_p00 = ((void*(*)(void*))(*(void***)pSub)[4 / 4])(pSub);
    char* pBody = *(char**)(pThis + 0x104);
    if (((char(*)(void*, void*, void*))(*(void***)pTarget)[0x380 / 4])(pTarget, pBody, &req)) {
        ((void(*)(void*, void*, void*))(*(void***)pTarget)[0x384 / 4])(pTarget, pBody, &req);
        ((void(*)(void*, void*))(*(void***)pBody)[0x374 / 4])(pBody, &req);
    } else {
        ((void(*)(void*, void*))(*(void***)pBody)[0x378 / 4])(pBody, &req);
    }
}

// retail 822DBE70 - PROVISIONAL name: builds a small request record from the body and sends it to pTarget's virtual 0x388.
void cActionManager_SendBodyRequest_822DBE70(char* pThis, char* pTarget, int nArg1, int nArg2)
{
    sBodyRequest822DBE70 req;
    req.m_n08 = nArg2;
    req.m_n04 = nArg1;
    req.m_f10 = Glob_820722DC;
    req.m_f14 = Glob_820722DC;
    req.m_f18 = Glob_820722DC;
    req.m_p00 = 0;
    req.m_b20 = 0;
    char* pSub = *(char**)(pThis + 0x104) + 0x18;
    req.m_p00 = ((void*(*)(void*))(*(void***)pSub)[4 / 4])(pSub);
    ((void(*)(void*, void*, void*))(*(void***)pTarget)[0x388 / 4])(pTarget, *(char**)(pThis + 0x104), &req);
}

extern char sub_823577A0(void* pSub, void* pObj); // retail 823577A0, declared only

// retail 822DCC50 - PROVISIONAL name: replaces the object at +0x8C: when 823577A0(+0xA0, old) rejects the old object it is detached (virtual 0x21C and
// SetOwner with null); the new object is stored, given virtual 0x21C with the owner and SetOwner.
void cActionManager_ReplaceAttachedObject_822DCC50(char* pThis, cNonGameBase* pObj, cNonGameBase* pOwner)
{
    cNonGameBase* pOld = *(cNonGameBase**)(pThis + 0x8C);
    if (pOld) {
        if ((unsigned char)sub_823577A0(pThis + 0xA0, pOld) == 0) {
            cNonGameBase* pCur = *(cNonGameBase**)(pThis + 0x8C);
            ((void(*)(void*, void*))(*(void***)pCur)[0x21C / 4])(pCur, 0);
            (*(cNonGameBase**)(pThis + 0x8C))->SetOwner(0);
        }
        *(cNonGameBase**)(pThis + 0x8C) = 0;
    }
    if (pObj) {
        *(cNonGameBase**)(pThis + 0x8C) = pObj;
        ((void(*)(void*, void*))(*(void***)pObj)[0x21C / 4])(pObj, pOwner);
        (*(cNonGameBase**)(pThis + 0x8C))->SetOwner(pOwner);
    }
}

// retail 822DCCF0 - PROVISIONAL name: stores an object at +0x84, runs its virtual 0x21C with the owner, then sets the owner.
void cActionManager_SetAttachedObject_822DCCF0(char* pThis, cNonGameBase* pObj, cNonGameBase* pOwner)
{
    *(cNonGameBase**)(pThis + 0x84) = pObj;
    ((void(*)(void*, void*))(*(void***)pObj)[0x21C / 4])(pObj, pOwner);
    (*(cNonGameBase**)(pThis + 0x84))->SetOwner(pOwner);
}

// retail 822DCD50 - PROVISIONAL name: detaches the object at +0x84 (virtual 0x21C and SetOwner with null) and clears it.
void cActionManager_ClearAttachedObject_822DCD50(char* pThis)
{
    cNonGameBase* pObj = *(cNonGameBase**)(pThis + 0x84);
    if (pObj) {
        ((void(*)(void*, void*))(*(void***)pObj)[0x21C / 4])(pObj, 0);
        (*(cNonGameBase**)(pThis + 0x84))->SetOwner(0);
        *(cNonGameBase**)(pThis + 0x84) = 0;
    }
}

extern char cActionLink_Clear_822D9488(void* pBlock);   // retail 822D9488 (cNetPlayerSession.cpp)
extern void sub_822DB680(char* pThis);   // retail 822DB680, declared only

// retail 822D9148 - PROVISIONAL name: resets the owner's action state. When the owner's +0x18 sub-object reports (vtbl+8), clears links
// (and body flags 0x10/0x20 at +0x234E unless the owner vtbl+0xC4 reports); then resets +0x1050/+0x107F/+0x1060 and notifies the owner (vtbl+0xAC) around 822DB680.
void cActionManager_ResetActionState_822D9148(char* pThis, int nArg)
{
    char bFlag = ((char(*)(void*))(*(void***)*(char**)(pThis + 0x104))[0xC4 / 4])(*(char**)(pThis + 0x104));
    void* pSub = *(char**)(pThis + 0x104) + 0x18;
    if (((char(*)(void*))(*(void***)pSub)[8 / 4])(pSub) != 0) {
        sub_822D9730(pThis);
        if (bFlag == 0)
            sub_822D9980(pThis);
        cActionLink_Clear_822D9488(pThis);
        if (bFlag == 0) {
            *(unsigned char*)(*(char**)(pThis + 0x104) + 0x234E) &= 0xEF;
            *(unsigned char*)(*(char**)(pThis + 0x104) + 0x234E) &= 0xDF;
        }
    }
    char* pOwner = *(char**)(pThis + 0x104);
    *(float*)(pOwner + 0x1050) = Glob_820722DC;
    *(unsigned char*)(pOwner + 0x107F) = 1;
    *(float*)(pOwner + 0x1060) = Glob_8306F480[0];
    *(float*)(pOwner + 0x1064) = Glob_8306F480[1];
    *(float*)(pOwner + 0x1068) = Glob_8306F480[2];
    *(float*)(pOwner + 0x106C) = Glob_8306F480[3];
    ((void(*)(void*, int))(*(void***)*(char**)(pThis + 0x104))[0xAC / 4])(*(char**)(pThis + 0x104), nArg);
    sub_822DB680(pThis);
    ((void(*)(void*, int))(*(void***)*(char**)(pThis + 0x104))[0xAC / 4])(*(char**)(pThis + 0x104), nArg);
}

// ---- adjustor thunks (PROVISIONAL names): re-base this, tail-call the cActionManager member ----
// retail 822A35F8: this += 5168 (secondary base subobject)
float cActionManager_Thunk_822A35F8(char* pThis)
{
    return cActionManager_GetCarryFraction_822D7600(pThis + 5168);
}

// retail 822DF358: this = *(this + 16)
void cActionManager_Thunk_822DF358(char* pThis, char* pTarget, int nArg1, int nArg2)
{
    cActionManager_SendBodyRequest_822DBE70(*(char**)(pThis + 16), pTarget, nArg1, nArg2);
}

// retail 822D6970 (PROVISIONAL name): passes an event (nType, nValue, nState) to the owner's linked object, to both
// action lists (counts at +0xA4 / +0xA5) and, for a non-zero type, to the extra action at +0xF4 / +0xF8
void cActionManager_SendEvent_822D6970(char* pThis, unsigned char nType, short nValue, unsigned char nState)
{
    typedef void (*tNotify)(void*, int*, unsigned char, short);
    int nEvent = nType;
    char* pOwner = *(char**)(pThis + 0x104);
    int nLink = *(int*)(pOwner + 0x141C);
    if (nLink != 0 && nLink != 0x20) {
        nLink = *(int*)(pOwner + 0x141C);
        void* pLinked = nLink ? (void*)(nLink - 0x20) : 0;
        ((tNotify)(*(void***)pLinked)[0x11C / 4])(pLinked, &nEvent, nState, nValue);
    }
    for (unsigned int i = 0; i < *(unsigned char*)(pThis + 0xA4); ++i) {
        void* pAction = ((void**)pThis)[i];
        ((tNotify)(*(void***)pAction)[0x38 / 4])(pAction, &nEvent, nState, nValue);
    }
    for (unsigned int j = 0; j < *(unsigned char*)(pThis + 0xA5); ++j) {
        void* pAction = ((void**)(pThis + 8))[j];
        ((tNotify)(*(void***)pAction)[0x38 / 4])(pAction, &nEvent, nState, nValue);
    }
    if (nType != 0) {
        void* pExtra;
        if (nType == 1) {
            pExtra = *(void**)(pThis + 0xF4);
            if (!pExtra)
                return;
        }
        else {
            pExtra = *(void**)(pThis + 0xF8);
            if (!pExtra)
                return;
        }
        ((tNotify)(*(void***)pExtra)[0x38 / 4])(pExtra, &nEvent, nState, nValue);
    }
}

// retail 822D8FD0 (PROVISIONAL name): the nPosition-th entry of the equipment list at +0x1DC, or 0. A temporary safe
// pointer is linked into the object's pointer list (+4) and unlinked again while the result is formed
struct sTempSafeLink
{
    int m_nUnknown0;
    sTempSafeLink* m_pPrev;
    sTempSafeLink* m_pNext;
};

int cActionManager_GetEquipment_822D8FD0(void* pThis, int nPosition)
{
    int* pNode = *(int**)((char*)pThis + 0x1DC);
    int i = 0;
    for (;;) {
        if (!pNode)
            return 0;
        if (i == nPosition)
            break;
        pNode = (int*)*pNode;
        ++i;
    }
    char* pObject = pNode[2] ? (char*)pNode[2] + 0x20 : 0;
    sTempSafeLink temp;
    char* pHead = 0;
    char* pNext = 0;
    if (pObject) {
        pHead = pObject + 4;
        pNext = *(char**)(pObject + 8);
        *(sTempSafeLink**)(pObject + 8) = &temp;
        *(sTempSafeLink**)(pNext + 8) = &temp;
    }
    int nResult = pObject ? (int)(pObject - 0x20) : 0;
    if (pObject) {
        *(char**)(pHead + 4) = pNext;
        *(char**)(pNext + 8) = pHead;
    }
    return nResult;
}

// retail 822DC248 (PROVISIONAL name): resets the two carry records (+0x2C.. and +0x60..), detaches the attached
// objects and clears the state header
extern const float g_f82BADF60, g_f82071FE0, g_f82BAE744; // retail 82BADF60 / 82071FE0 / 82BAE744
void cActionManager_ResetCarry_822DC248(char* pThis)
{
    *(int*)(pThis + 0x2C) = 0;
    pThis[0x3C] = 0;
    *(float*)(pThis + 0x30) = g_f82BADF60;
    pThis[0x3D] = 0;
    *(float*)(pThis + 0x34) = g_f82071FE0;
    pThis[0x3E] = 0;
    *(float*)(pThis + 0x38) = g_f82071FE0;
    pThis[0x3F] = 0;
    pThis[0x40] = 0;
    pThis[0x41] = 0;
    pThis[0x42] = 0;
    *(int*)(pThis + 0x60) = 0;
    *(float*)(pThis + 0x64) = g_f82BADF60;
    pThis[0x70] = 0;
    *(float*)(pThis + 0x68) = g_f82071FE0;
    pThis[0x71] = 0;
    *(float*)(pThis + 0x6C) = g_f82071FE0;
    pThis[0x72] = 0;
    pThis[0x73] = 0;
    pThis[0x74] = 0;
    pThis[0x75] = 0;
    pThis[0x76] = 0;
    cActionManager_ClearAttachedObject_822DCD50(pThis);
    cNonGameBase* pOld = *(cNonGameBase**)(pThis + 0x8C);
    if (pOld) {
        if ((unsigned char)sub_823577A0(pThis + 0xA0, pOld) == 0) {
            typedef void (*tSetActive)(void*, int);
            pOld = *(cNonGameBase**)(pThis + 0x8C);
            ((tSetActive)(*(void***)pOld)[0x21C / 4])(pOld, 0);
            (*(cNonGameBase**)(pThis + 0x8C))->SetOwner(0);
        }
        *(int*)(pThis + 0x8C) = 0;
    }
    pThis[0] = 2;
    *(int*)(pThis + 0x94) = -1;
    *(float*)(pThis + 0x90) = g_f82BAE744;
    pThis[4] = 0;
    pThis[5] = 0;
    *(short*)(pThis + 6) = 0;
    *(int*)(pThis + 8) = 0;
    *(short*)(pThis + 0xC) = 0;
    *(int*)(pThis + 0x80) = 0;
    pThis[0x88] = 0;
    pThis[0xE] = 0;
    pThis[0xF] = 0;
    *(int*)(pThis + 0x7C) = 0;
    *(int*)(pThis + 0x78) = 0;
    pThis[1] = (char)0x84;
    pThis[2] = (pThis[2] & 0xF) | 0x10;
}

// retail 822DB298 (PROVISIONAL name): when the character is of the class at 82E523F0 (test through +0x34), offers the
// "stop" message to its action manager; otherwise, for the other classes, sends state 0x16 to its animation object
extern void* g_pUnknown82E523F0;    // retail 82E523F0
extern void* g_pUnknown8306BC4C;    // retail 8306BC4C
extern void* g_pUnknown8306BBFC;    // retail 8306BBFC
extern void sub_822CE7E8(void* pThis);                          // retail 822CE7E8
extern void sub_82989808(void* pThis, int a, int b, int c);     // retail 82989808
void cActionManager_Interrupt_822DB298(void* pUnused, char* pCharacter)
{
    typedef char (*tIsA)(void*, void*);
    typedef void (*tVoid)(void*);
    typedef void* (*tGet)(void*);
    typedef void (*tSetState)(void*, int, int, int);
    void* pClassInfo = pCharacter + 0x34;
    if (((tIsA)(*(void***)pClassInfo)[1])(pClassInfo, g_pUnknown82E523F0)) {
        ((tVoid)(*(void***)pCharacter)[0x3A0 / 4])(pCharacter);
        void* pItems = ((tGet)(*(void***)pCharacter)[0x260 / 4])(pCharacter);
        if (pItems)
            cActionManager_ForEachSubItem_822DB220((char*)pItems);
        char* pMsg = (char*)&Glob_82BAE87C;
        pMsg[9] = 0;
        pMsg[0xB] &= 0x1F;
        *(int*)(pMsg + 4) = 0;
        pMsg[0xA] = 10;
        cActionManager_OfferToHandlers_822DB978(pCharacter + 0x1430);
        char* pVehicle = *(char**)(pCharacter + 0x934);
        if (pVehicle && pVehicle[0x524])
            sub_822CE7E8(pVehicle);
    }
    else {
        ((tVoid)(*(void***)pCharacter)[0x3A0 / 4])(pCharacter);
        void* pItems = ((tGet)(*(void***)pCharacter)[0x260 / 4])(pCharacter);
        if (pItems)
            cActionManager_ForEachSubItem_822DB220((char*)pItems);
        if (((tIsA)(*(void***)pClassInfo)[1])(pClassInfo, g_pUnknown8306BC4C) ||
            !((tIsA)(*(void***)pClassInfo)[1])(pClassInfo, g_pUnknown8306BBFC)) {
            void* pAnim = ((tGet)(*(void***)pCharacter)[0x260 / 4])(pCharacter);
            if (pAnim) {
                sub_82989808(pAnim, 6, 1, 0);
                ((tSetState)(*(void***)pCharacter)[0x28C / 4])(pCharacter, 0x16, 1, 1);
            }
        }
    }
}

// retail 822DB440 (PROVISIONAL name): the counterpart of 822DB298: puts the character (class at 82E523F0) or its
// animation object back into the normal state
extern char g_Unknown82E508C0[];                                 // retail 82E508C0
extern void sub_822CE448(void* pThis, void* pArg);               // retail 822CE448
extern void cDynamicBody_PromoteBodyState_82489F50(void* pThis); // retail 82489F50
void cActionManager_Restore_822DB440(char* pCharacter)
{
    typedef char (*tIsA)(void*, void*);
    typedef void (*tVoid)(void*);
    typedef void* (*tGet)(void*);
    typedef unsigned short (*tGetShort)(void*);
    typedef unsigned char (*tGetByte)(void*);
    typedef void (*tSetState)(void*, int, int, int);
    void* pClassInfo = pCharacter + 0x34;
    if (((tIsA)(*(void***)pClassInfo)[1])(pClassInfo, g_pUnknown82E523F0)) {
        ((tVoid)(*(void***)pCharacter)[0x3A4 / 4])(pCharacter);
        char* pMsg = (char*)&Glob_82BAE87C;
        pMsg[9] = 0;
        pMsg[0xB] &= 0x1F;
        *(int*)(pMsg + 4) = 0;
        pMsg[0xA] = 10;
        cActionManager_OfferToHandlers_822DB978(pCharacter + 0x1430);
        void* pVehicle = *(void**)(pCharacter + 0x934);
        if (pVehicle)
            sub_822CE448(pVehicle, g_Unknown82E508C0);
    }
    else {
        ((tVoid)(*(void***)pCharacter)[0x3A4 / 4])(pCharacter);
        if (!((tIsA)(*(void***)pClassInfo)[1])(pClassInfo, g_pUnknown8306BBFC)) {
            if (((tGet)(*(void***)pCharacter)[0x260 / 4])(pCharacter)) {
                sub_82989808(((tGet)(*(void***)pCharacter)[0x260 / 4])(pCharacter), 4, 1, 0);
                unsigned int nHigh = ((tGetShort)(*(void***)pCharacter)[0x2C0 / 4])(pCharacter);
                unsigned int nLow = ((tGetByte)(*(void***)pCharacter)[0x2BC / 4])(pCharacter);
                ((tSetState)(*(void***)pCharacter)[0x28C / 4])(pCharacter, (nHigh << 16) | nLow, 1, 1);
            }
        }
    }
    cDynamicBody_PromoteBodyState_82489F50(pCharacter);
}

// retail 822DB680 (PROVISIONAL name): detaches the owner from what it is using, restores its health and resets its
// action state
extern void sub_822D92D0(char* pThis);                           // retail 822D92D0
extern void sub_822D39C0(char* pThis);                           // retail 822D39C0
void cActionManager_Revive_822DB680(char* pThis)
{
    typedef char (*tBool)(void*);
    typedef void* (*tGet)(void*);
    typedef void (*tVoid)(void*);
    typedef char (*tIsA)(void*, void*);
    typedef void (*tArg)(void*, void*);
    char* pOwner = *(char**)(pThis + 0x104);
    char bDead = ((tBool)(*(void***)pOwner)[0xC4 / 4])(pOwner);
    pOwner = *(char**)(pThis + 0x104);
    if (!bDead && ((tBool)(*(void***)pOwner)[0x214 / 4])(pOwner)) {
        pOwner = *(char**)(pThis + 0x104);
        char* pUsed = (char*)((tGet)(*(void***)pOwner)[0x218 / 4])(pOwner);
        if (pUsed && !((tIsA)(*(void***)(pUsed + 0x34))[1])(pUsed + 0x34, g_pClass_cDynamicBody))
            pUsed = 0;
        // ORIGINAL BUG: called even when the object is null or not a dynamic body
        ((tArg)(*(void***)pUsed)[0x220 / 4])(pUsed, *(void**)(pThis + 0x104));
    }
    if (*(void**)(*(char**)(pThis + 0x104) + 0x934))
        sub_822D92D0(pThis);
    if (!bDead) {
        pOwner = *(char**)(pThis + 0x104);
        ((cGameBase*)pOwner)->SetHealth(*(float*)(pOwner + 0x198) * *(float*)(pOwner + 0x194));
        pOwner = *(char**)(pThis + 0x104);
        *(float*)(pOwner + 0x2330) = *(float*)(*(char**)(pOwner + 0x1354) + 0x224);
    }
    pOwner = *(char**)(pThis + 0x104);
    ((tVoid)(*(void***)pOwner)[0x170 / 4])(pOwner);
    if (!bDead)
        sub_822D39C0(pThis);
    int nLink = *(int*)(*(char**)(pThis + 0x104) + 0x141C);
    if (nLink != 0 && nLink != 0x20) {
        nLink = *(int*)(*(char**)(pThis + 0x104) + 0x141C);
        void* pLinked = nLink ? (void*)(nLink - 0x20) : 0;
        ((tVoid)(*(void***)pLinked)[0x14C / 4])(pLinked);
    }
}

// retail 822D6AD0 (PROVISIONAL name): delivers a hit/message to every listening action (+0x20 negative) of both action
// lists, the 21 fixed slots (+0x1C) and the extra list (+0x70, count at +0xA6)
extern unsigned int g_nUnknown8307107C;                          // retail 8307107C
static __forceinline void DeliverHit(void* pAction, void* pMsg)
{
    typedef void (*tHit)(void*, void*);
    if (*(int*)((char*)pAction + 0x20) < 0)
        ((tHit)(*(void***)pAction)[0x3C / 4])(pAction, pMsg);
}

void cActionManager_OfferHit_822D6AD0(char* pThis, void* pMsg)
{
    typedef char (*tBool)(void*);
    if ((*(char**)(pThis + 0x104))[0x234E] & 0x20)
        return;
    for (unsigned int i = 0; i < *(unsigned char*)(pThis + 0xA4); ++i)
        DeliverHit(((void**)pThis)[i], pMsg);
    for (unsigned int j = 0; j < *(unsigned char*)(pThis + 0xA5); ++j)
        DeliverHit(((void**)(pThis + 8))[j], pMsg);
    bool bSkip = false;
    if (g_nUnknown8307107C <= *(unsigned int*)(pThis + 0x10C) && *(int*)((char*)pMsg + 0x80) != 3) {
        void* pOwner = *(void**)(pThis + 0x104);
        if (((tBool)(*(void***)pOwner)[0xC4 / 4])(pOwner))
            bSkip = true;
    }
    if (bSkip)
        return;
    void** ppSlot = (void**)(pThis + 0x1C);
    for (int n = 0; n < 0x15; ++n, ++ppSlot) {
        if (*ppSlot)
            DeliverHit(*ppSlot, pMsg);
    }
    for (unsigned int k = 0; k < *(unsigned char*)(pThis + 0xA6); ++k)
        DeliverHit(((void**)(pThis + 0x70))[k], pMsg);
}

// retail 822DCBB0. PROVISIONAL name
void cActionManager_SetUserObject_822DCBB0(char* pThis, char* pObject, int nUser)
{
    char* pOld = *(char**)(pThis + 0x7C);
    if (pOld == 0) {
        if (pObject == 0) {
            return;
        }
        *(char**)(pThis + 0x7C) = pObject;
        int* pSlots = (int*)(pObject + 0x1170);
        for (unsigned int i = 0; i < 12; i++) {
            if (pSlots[i] == 0 || pSlots[i] == nUser) {
                pSlots[i] = nUser;
                return;
            }
        }
        return;
    }
    int* pSlots = (int*)(pOld + 0x1170);
    for (unsigned int i = 0; i < 12; i++) {
        if (pSlots[i] == nUser) {
            pSlots[i] = 0;
            break;
        }
    }
    *(char**)(pThis + 0x7C) = pObject;
}
