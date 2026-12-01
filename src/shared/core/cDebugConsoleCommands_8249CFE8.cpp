// PROVISIONAL file: debug console commands registered by retail 8249CFE8. Which retail .cpp held them is unknown;
// command names come from the registration strings, globals are named after the first command using them.
// Generated from retail by instruction-shape templates (toggle, enable, float set/show).
#include "graphicaldebug/console.h"
#include <stdio.h>

bool g_bPhytst = false; // retail 82DE3EBA
bool g_bRaymaterialtest = false; // retail 82DE3EBB
bool g_bPhysurf = false; // retail 82DE3ED4
bool g_bAudsurf = false; // retail 82DE3ED5
bool g_bPhystats = false; // retail 82DE3ED6
bool g_bRagdoll = false; // retail 82DE3ED7
bool g_bActivator = false; // retail 82DE3ED8
bool g_bPathphantom = false; // retail 82DE3ED9
bool g_bPhyskids = false; // retail 82DE3EDA
bool g_bPhycm = false; // retail 82DE3EDB
bool g_bPhyhp = false; // retail 82DE3EDC
bool g_bPhygraph = false; // retail 82DE3EE1

// retail 8249BCE8: console command "phygraph".
void ConsoleCmd_phygraph(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // FUNCTIONAL: retail tests the unmasked !flag result; ours re-masks the bool (clrlwi), 100 vs 96 bytes.
    // Tried: if/else on the old value with constant stores (80 bytes), an int local for !flag (108 bytes).
    g_bPhygraph = !g_bPhygraph;
    if (g_bPhygraph)
    {
        GDb::ConsoleOutput(L"Physics Timing Graph ON");
    }
    else
    {
        GDb::ConsoleOutput(L"Physics Timing Graph OFF");
    }
}

// retail 8249BD48: console command "phytst".
void ConsoleCmd_phytst(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // FUNCTIONAL: retail tests the unmasked !flag result; ours re-masks the bool (clrlwi), 100 vs 96 bytes.
    // Tried: if/else on the old value with constant stores (80 bytes), an int local for !flag (108 bytes).
    g_bPhytst = !g_bPhytst;
    if (g_bPhytst)
    {
        GDb::ConsoleOutput(L"Physics Test ON");
    }
    else
    {
        GDb::ConsoleOutput(L"Physics Test OFF");
    }
}

// retail 8249BDA8: console command "raymaterialtest".
void ConsoleCmd_raymaterialtest(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // FUNCTIONAL: retail tests the unmasked !flag result; ours re-masks the bool (clrlwi), 100 vs 96 bytes.
    // Tried: if/else on the old value with constant stores (80 bytes), an int local for !flag (108 bytes).
    g_bRaymaterialtest = !g_bRaymaterialtest;
    if (g_bRaymaterialtest)
    {
        GDb::ConsoleOutput(L"Physics Ray Material Test ON");
    }
    else
    {
        GDb::ConsoleOutput(L"Physics Ray Material Test OFF");
    }
}

// retail 8249BE08: console command "physurf".
void ConsoleCmd_physurf(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // FUNCTIONAL: retail tests the unmasked !flag result; ours re-masks the bool (clrlwi), 100 vs 96 bytes.
    // Tried: if/else on the old value with constant stores (80 bytes), an int local for !flag (108 bytes).
    g_bPhysurf = !g_bPhysurf;
    if (g_bPhysurf)
    {
        GDb::ConsoleOutput(L"Physics Materials ON");
    }
    else
    {
        GDb::ConsoleOutput(L"Physics Materials OFF");
    }
}

// retail 8249BE68: console command "audsurf".
void ConsoleCmd_audsurf(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // FUNCTIONAL: retail tests the unmasked !flag result; ours re-masks the bool (clrlwi), 100 vs 96 bytes.
    // Tried: if/else on the old value with constant stores (80 bytes), an int local for !flag (108 bytes).
    g_bAudsurf = !g_bAudsurf;
    if (g_bAudsurf)
    {
        GDb::ConsoleOutput(L"Audio Materials ON");
    }
    else
    {
        GDb::ConsoleOutput(L"Audio Materials OFF");
    }
}

// retail 8249BEC8: console command "phystats".
void ConsoleCmd_phystats(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // FUNCTIONAL: retail tests the unmasked !flag result; ours re-masks the bool (clrlwi), 100 vs 96 bytes.
    // Tried: if/else on the old value with constant stores (80 bytes), an int local for !flag (108 bytes).
    g_bPhystats = !g_bPhystats;
    if (g_bPhystats)
    {
        GDb::ConsoleOutput(L"Physics Test ON");
    }
    else
    {
        GDb::ConsoleOutput(L"Physics Test OFF");
    }
}

// retail 8249BF28: console command "physkids".
void ConsoleCmd_physkids(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // FUNCTIONAL: retail tests the unmasked !flag result; ours re-masks the bool (clrlwi), 100 vs 96 bytes.
    // Tried: if/else on the old value with constant stores (80 bytes), an int local for !flag (108 bytes).
    g_bPhyskids = !g_bPhyskids;
    if (g_bPhyskids)
    {
        GDb::ConsoleOutput(L"Physics Skids ON");
    }
    else
    {
        GDb::ConsoleOutput(L"Physics Skids OFF");
    }
}

// retail 8249BF88: console command "phycm".
void ConsoleCmd_phycm(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // FUNCTIONAL: retail tests the unmasked !flag result; ours re-masks the bool (clrlwi), 100 vs 96 bytes.
    // Tried: if/else on the old value with constant stores (80 bytes), an int local for !flag (108 bytes).
    g_bPhycm = !g_bPhycm;
    if (g_bPhycm)
    {
        GDb::ConsoleOutput(L"Physics CM ON");
    }
    else
    {
        GDb::ConsoleOutput(L"Physics CM OFF");
    }
}

// retail 8249BFE8: console command "phyhp".
void ConsoleCmd_phyhp(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // FUNCTIONAL: retail tests the unmasked !flag result; ours re-masks the bool (clrlwi), 100 vs 96 bytes.
    // Tried: if/else on the old value with constant stores (80 bytes), an int local for !flag (108 bytes).
    g_bPhyhp = !g_bPhyhp;
    if (g_bPhyhp)
    {
        GDb::ConsoleOutput(L"Physics HP ON");
    }
    else
    {
        GDb::ConsoleOutput(L"Physics HP OFF");
    }
}

// retail 8249C048: console command "ragdoll".
void ConsoleCmd_ragdoll(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // FUNCTIONAL: retail tests the unmasked !flag result; ours re-masks the bool (clrlwi), 100 vs 96 bytes.
    // Tried: if/else on the old value with constant stores (80 bytes), an int local for !flag (108 bytes).
    g_bRagdoll = !g_bRagdoll;
    if (g_bRagdoll)
    {
        GDb::ConsoleOutput(L"Display Ragdoll ON");
    }
    else
    {
        GDb::ConsoleOutput(L"Display Ragdoll OFF");
    }
}

// retail 8249C0A8: console command "activator".
void ConsoleCmd_activator(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // FUNCTIONAL: retail tests the unmasked !flag result; ours re-masks the bool (clrlwi), 100 vs 96 bytes.
    // Tried: if/else on the old value with constant stores (80 bytes), an int local for !flag (108 bytes).
    g_bActivator = !g_bActivator;
    if (g_bActivator)
    {
        GDb::ConsoleOutput(L"Display Activator ON");
    }
    else
    {
        GDb::ConsoleOutput(L"Display Activator OFF");
    }
}

// retail 8249C108: console command "pathphantom".
void ConsoleCmd_pathphantom(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // FUNCTIONAL: retail tests the unmasked !flag result; ours re-masks the bool (clrlwi), 100 vs 96 bytes.
    // Tried: if/else on the old value with constant stores (80 bytes), an int local for !flag (108 bytes).
    g_bPathphantom = !g_bPathphantom;
    if (g_bPathphantom)
    {
        GDb::ConsoleOutput(L"Display Path Phantom ON");
    }
    else
    {
        GDb::ConsoleOutput(L"Display Path Phantom OFF");
    }
}
