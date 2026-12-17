// Static handler registrations (PROVISIONAL grouping and names): look the class id up in the handler map of the registry
// singleton (82463C30 / 8246E238) and store the handler function in the slot. Ids and handlers keep their retail addresses.
#include <map>
#include "fundamental/Memory.h"

// PROVISIONAL name: class id to attribute handler.
typedef std::map<unsigned int, void*, std::less<unsigned int>,
                 Fun_Runtime::cAllocator<std::pair<const unsigned int, void*>, static_cast<eMemType>(35)> > HandlerMap;

// Not optimised: otherwise LTCG sees into these and the matched registrations below reorder.
#pragma optimize("", off)
// retail 82463C30 (PROVISIONAL name): the registry, built on first use.
void* GetHandlerRegistry()
{
    static HandlerMap s_Map;
    return &s_Map;
}

// retail 8246E238 (PROVISIONAL name): the slot for a class id.
void** HandlerSlot(void* pRegistry, const int* pKey)
{
    return &(*static_cast<HandlerMap*>(pRegistry))[*pKey];
}
#pragma optimize("", on)

extern int g_nHandlerId_82E523F0; // retail 82E523F0
extern void Handler_82463900(); // retail 82463900
extern int g_nHandlerId_8306BBFC; // retail 8306BBFC
extern void Handler_82463900(); // retail 82463900
extern int g_nHandlerId_83071074; // retail 83071074
extern void Handler_824751D0(); // retail 824751D0
extern int g_nHandlerId_830710A8; // retail 830710A8
extern void Handler_824751D0(); // retail 824751D0
extern int g_nHandlerId_830710D4; // retail 830710D4
extern void Handler_824751D0(); // retail 824751D0
extern int g_nHandlerId_830710E4; // retail 830710E4
extern void Handler_824751D0(); // retail 824751D0
extern int g_nHandlerId_830710E8; // retail 830710E8
extern void Handler_824751D0(); // retail 824751D0
extern int g_nHandlerId_830710F0; // retail 830710F0
extern void Handler_824751D0(); // retail 824751D0
extern int g_nHandlerId_830710F8; // retail 830710F8
extern void Handler_824751D0(); // retail 824751D0
extern int g_nHandlerId_8307DB20; // retail 8307DB20
extern void Handler_824757D0(); // retail 824757D0
extern int g_nHandlerId_830966F0; // retail 830966F0
extern void Handler_82463900(); // retail 82463900
extern int g_nHandlerId_830A33AC; // retail 830A33AC
extern void Handler_82463900(); // retail 82463900
extern int g_nHandlerId_8307DB24; // retail 8307DB24
extern void Handler_82476EA0(); // retail 82476EA0
extern int g_nHandlerId_830A771C; // retail 830A771C
extern void Handler_82479158(); // retail 82479158
extern int g_nHandlerId_8309E218; // retail 8309E218
extern void Handler_82463900(); // retail 82463900

void StaticInit_Handler_82B28758() // retail 82B28758
{
    int nKey = g_nHandlerId_82E523F0;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_82463900;
}

void StaticInit_Handler_82B287A8() // retail 82B287A8
{
    int nKey = g_nHandlerId_8306BBFC;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_82463900;
}

void StaticInit_Handler_82B287F8() // retail 82B287F8
{
    int nKey = g_nHandlerId_83071074;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_824751D0;
}

void StaticInit_Handler_82B28848() // retail 82B28848
{
    int nKey = g_nHandlerId_830710A8;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_824751D0;
}

void StaticInit_Handler_82B28898() // retail 82B28898
{
    int nKey = g_nHandlerId_830710D4;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_824751D0;
}

void StaticInit_Handler_82B288E8() // retail 82B288E8
{
    int nKey = g_nHandlerId_830710E4;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_824751D0;
}

void StaticInit_Handler_82B28938() // retail 82B28938
{
    int nKey = g_nHandlerId_830710E8;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_824751D0;
}

void StaticInit_Handler_82B28988() // retail 82B28988
{
    int nKey = g_nHandlerId_830710F0;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_824751D0;
}

void StaticInit_Handler_82B289D8() // retail 82B289D8
{
    int nKey = g_nHandlerId_830710F8;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_824751D0;
}

void StaticInit_Handler_82B28A28() // retail 82B28A28
{
    int nKey = g_nHandlerId_8307DB20;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_824757D0;
}

void StaticInit_Handler_82B28A78() // retail 82B28A78
{
    int nKey = g_nHandlerId_830966F0;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_82463900;
}

void StaticInit_Handler_82B28AC8() // retail 82B28AC8
{
    int nKey = g_nHandlerId_830A33AC;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_82463900;
}

void StaticInit_Handler_82B28B18() // retail 82B28B18
{
    int nKey = g_nHandlerId_8307DB24;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_82476EA0;
}

void StaticInit_Handler_82B28B68() // retail 82B28B68
{
    int nKey = g_nHandlerId_830A771C;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_82479158;
}

void StaticInit_Handler_82B28BB8() // retail 82B28BB8
{
    int nKey = g_nHandlerId_8309E218;
    *HandlerSlot(GetHandlerRegistry(), &nKey) = (void*)Handler_82463900;
}
