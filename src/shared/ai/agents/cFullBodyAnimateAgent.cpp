// cFullBodyAnimateAgent (evidenced by the RetName string "FullBodyAnimateAgent"; agent base unmodelled)

// retail 8218F960 (no .pdata): RetName virtual of cFullBodyAnimateAgent (PROVISIONAL free-function form)
const char* cFullBodyAnimateAgent_RetName_8218F960(void* pThis)
{
    return "FullBodyAnimateAgent";
}

// retail 8218FA10 - PROVISIONAL name: cFullBodyAnimateAgent stop handler (when +0x78 is set: switches the entity's animation mode field to 1 and clears its +0xA81, as cCharacterEntityIF::StopFullBodyAnimation does).
void AI_cFullBodyAnimateAgent_Stop_8218FA10(char* pThis)
{
    if (pThis[0x78] == 0)
        return;
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pHost = *(char**)(pEntity + 0x124);
    unsigned char* pByte = (unsigned char*)((pHost ? pHost - 0x20 : (char*)0) + 0x1430 + 0x4A0);
    *pByte = (*pByte & 0x1F) | 0x20;
    pEntity[0xA81] = 0;
}
