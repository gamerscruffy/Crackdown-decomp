// Two-argument error setters (PROVISIONAL grouping and names): fill the error record with a code, then report it through the
// checker together with the output slot and its size (see ErrorSetters.cpp for the three-argument form).
extern void* InitErrorRecord(void* pRecord, int nCode); // retail 8269B3C8
extern void ReportError(void* pRecord, void* pSlot, int nSize); // retail 82A6F950

void ErrorSetter2_8269B390(void* pRecord, void* pSlot) // retail 8269B390
{
    ReportError(InitErrorRecord(pRecord, 6), pSlot, 8);
}

void ErrorSetter2_8269B940(void* pRecord, void* pSlot) // retail 8269B940
{
    ReportError(InitErrorRecord(pRecord, 2046), pSlot, 16);
}

void ErrorSetter2_826E3990(void* pRecord, void* pSlot) // retail 826E3990
{
    ReportError(InitErrorRecord(pRecord, 11), pSlot, 4);
}

void ErrorSetter2_826E3A10(void* pRecord, void* pSlot) // retail 826E3A10
{
    ReportError(InitErrorRecord(pRecord, 17), pSlot, 4);
}

void ErrorSetter2_826FA1F0(void* pRecord, void* pSlot) // retail 826FA1F0
{
    ReportError(InitErrorRecord(pRecord, 2010), pSlot, 4);
}

void ErrorSetter2_826FA928(void* pRecord, void* pSlot) // retail 826FA928
{
    ReportError(InitErrorRecord(pRecord, 2007), pSlot, 8);
}

void ErrorSetter2_826FA9A8(void* pRecord, void* pSlot) // retail 826FA9A8
{
    ReportError(InitErrorRecord(pRecord, 27), pSlot, 4);
}

void ErrorSetter2_826FAAC0(void* pRecord, void* pSlot) // retail 826FAAC0
{
    ReportError(InitErrorRecord(pRecord, 2006), pSlot, 8);
}

void ErrorSetter2_826FAC00(void* pRecord, void* pSlot) // retail 826FAC00
{
    ReportError(InitErrorRecord(pRecord, 2000), pSlot, 4);
}

void ErrorSetter2_826FAD60(void* pRecord, void* pSlot) // retail 826FAD60
{
    ReportError(InitErrorRecord(pRecord, 2039), pSlot, 4);
}

void ErrorSetter2_826FADE0(void* pRecord, void* pSlot) // retail 826FADE0
{
    ReportError(InitErrorRecord(pRecord, 2002), pSlot, 4);
}

