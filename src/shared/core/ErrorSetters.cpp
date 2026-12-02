// Error-code setters (PROVISIONAL grouping and names): fill the error record at the first argument with a code, report it
// through the checker at 82A6F950 together with the output slot and its size, then store the value into the slot.
extern void* InitErrorRecord(void* pRecord, int nCode); // retail 8269B3C8 (leaf, returns its first argument)
extern void ReportError(void* pRecord, void* pSlot, int nSize); // retail 82A6F950

void ErrorSetter_8269B620(void* pRecord, int* pSlot, int nValue) // retail 8269B620
{
    void* pInit = InitErrorRecord(pRecord, 0x7D8);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_8269B6D0(void* pRecord, int* pSlot, int nValue) // retail 8269B6D0
{
    void* pInit = InitErrorRecord(pRecord, 0x7DC);
    ReportError(pInit, pSlot, 8);
    *pSlot = nValue;
}

void ErrorSetter_8269B720(void* pRecord, int* pSlot, int nValue) // retail 8269B720
{
    void* pInit = InitErrorRecord(pRecord, 0x7DB);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_8269B9C0(void* pRecord, int* pSlot, int nValue) // retail 8269B9C0
{
    void* pInit = InitErrorRecord(pRecord, 0x7FF);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_8269BF38(void* pRecord, int* pSlot, int nValue) // retail 8269BF38
{
    void* pInit = InitErrorRecord(pRecord, 0x7D1);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_826DDC50(void* pRecord, int* pSlot, int nValue) // retail 826DDC50
{
    void* pInit = InitErrorRecord(pRecord, 0x12);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_826E3728(void* pRecord, int* pSlot, int nValue) // retail 826E3728
{
    void* pInit = InitErrorRecord(pRecord, 0x28);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_826E3778(void* pRecord, int* pSlot, int nValue) // retail 826E3778
{
    void* pInit = InitErrorRecord(pRecord, 0x1A);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_826E37C8(void* pRecord, int* pSlot, int nValue) // retail 826E37C8
{
    void* pInit = InitErrorRecord(pRecord, 0x2B);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_826E3BA8(void* pRecord, int* pSlot, int nValue) // retail 826E3BA8
{
    void* pInit = InitErrorRecord(pRecord, 0x1C);
    ReportError(pInit, pSlot, 8);
    *pSlot = nValue;
}

void ErrorSetter_826E3C80(void* pRecord, int* pSlot, int nValue) // retail 826E3C80
{
    void* pInit = InitErrorRecord(pRecord, 0x13);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_826F9AD0(void* pRecord, int* pSlot, int nValue) // retail 826F9AD0
{
    void* pInit = InitErrorRecord(pRecord, 0x7EC);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_826FA358(void* pRecord, int* pSlot, int nValue) // retail 826FA358
{
    void* pInit = InitErrorRecord(pRecord, 0x7E8);
    ReportError(pInit, pSlot, 8);
    *pSlot = nValue;
}

void ErrorSetter_826FA3F0(void* pRecord, int* pSlot, int nValue) // retail 826FA3F0
{
    void* pInit = InitErrorRecord(pRecord, 0x7E3);
    ReportError(pInit, pSlot, 8);
    *pSlot = nValue;
}

void ErrorSetter_826FA728(void* pRecord, int* pSlot, int nValue) // retail 826FA728
{
    void* pInit = InitErrorRecord(pRecord, 0x7D9);
    ReportError(pInit, pSlot, 8);
    *pSlot = nValue;
}

void ErrorSetter_826FA878(void* pRecord, int* pSlot, int nValue) // retail 826FA878
{
    void* pInit = InitErrorRecord(pRecord, 0x803);
    ReportError(pInit, pSlot, 20);
    *pSlot = nValue;
}

void ErrorSetter_826FAA28(void* pRecord, int* pSlot, int nValue) // retail 826FAA28
{
    void* pInit = InitErrorRecord(pRecord, 0x7D3);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_826FACC8(void* pRecord, int* pSlot, int nValue) // retail 826FACC8
{
    void* pInit = InitErrorRecord(pRecord, 0x7F8);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_826FAF70(void* pRecord, int* pSlot, int nValue) // retail 826FAF70
{
    void* pInit = InitErrorRecord(pRecord, 0x4);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_826FAFC0(void* pRecord, int* pSlot, int nValue) // retail 826FAFC0
{
    void* pInit = InitErrorRecord(pRecord, 0x20);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}

void ErrorSetter_82A75E48(void* pRecord, int* pSlot, int nValue) // retail 82A75E48
{
    void* pInit = InitErrorRecord(pRecord, 0x7E7);
    ReportError(pInit, pSlot, 4);
    *pSlot = nValue;
}
