// Hand-decompiled small functions (PROVISIONAL names).

extern void* g_Registry_82DE25A4; // retail 82DE25A4
extern void Registry_Remove_8231FE10(void* registry, void* entry); // retail 8231FE10

// retail 82130F60: unregisters the three embedded entries (+0x44, +0x24, +0x4) from the global registry,
// re-checking the global each time since the callee may clear it.
void RegistryUnlinkEntries(char* obj) // retail 82130F60
{
    if (g_Registry_82DE25A4) {
        Registry_Remove_8231FE10(g_Registry_82DE25A4, obj + 0x44);
        if (g_Registry_82DE25A4) {
            Registry_Remove_8231FE10(g_Registry_82DE25A4, obj + 0x24);
            if (g_Registry_82DE25A4) {
                Registry_Remove_8231FE10(g_Registry_82DE25A4, obj + 4);
            }
        }
    }
}
