// Shutdown tails (PROVISIONAL grouping and names): run a subsystem step, the two trailing cleanups, and return the step result.

extern void StaticCall_8293D600(); // retail 8293D600
extern void StaticCall_8293EBD8(); // retail 8293EBD8

extern int Step_82558B90(); // retail 82558B90
extern int Step_82558F78(); // retail 82558F78
extern int Step_82559370(); // retail 82559370
extern int Step_825597D0(); // retail 825597D0
extern int Step_82559BC8(); // retail 82559BC8
extern int Step_8255A198(); // retail 8255A198
extern int Step_8255A580(); // retail 8255A580
extern int Step_8255A9C8(); // retail 8255A9C8
extern int Step_8255AC60(); // retail 8255AC60
extern int Step_8255B0D8(); // retail 8255B0D8
extern int Step_8255B478(); // retail 8255B478
extern int Step_8255B860(); // retail 8255B860

int ShutdownTail_82557020() // retail 82557020
{
    int nResult = Step_82558B90();
    StaticCall_8293D600();
    StaticCall_8293EBD8();
    return nResult;
}

int ShutdownTail_825571F8() // retail 825571F8
{
    int nResult = Step_82558F78();
    StaticCall_8293D600();
    StaticCall_8293EBD8();
    return nResult;
}

int ShutdownTail_82557300() // retail 82557300
{
    int nResult = Step_82559370();
    StaticCall_8293D600();
    StaticCall_8293EBD8();
    return nResult;
}

int ShutdownTail_82557408() // retail 82557408
{
    int nResult = Step_825597D0();
    StaticCall_8293D600();
    StaticCall_8293EBD8();
    return nResult;
}

int ShutdownTail_82557510() // retail 82557510
{
    int nResult = Step_82559BC8();
    StaticCall_8293D600();
    StaticCall_8293EBD8();
    return nResult;
}

int ShutdownTail_82557608() // retail 82557608
{
    int nResult = Step_8255A198();
    StaticCall_8293D600();
    StaticCall_8293EBD8();
    return nResult;
}

int ShutdownTail_82557710() // retail 82557710
{
    int nResult = Step_8255A580();
    StaticCall_8293D600();
    StaticCall_8293EBD8();
    return nResult;
}

int ShutdownTail_82557808() // retail 82557808
{
    int nResult = Step_8255A9C8();
    StaticCall_8293D600();
    StaticCall_8293EBD8();
    return nResult;
}

int ShutdownTail_82557910() // retail 82557910
{
    int nResult = Step_8255AC60();
    StaticCall_8293D600();
    StaticCall_8293EBD8();
    return nResult;
}

int ShutdownTail_82557A08() // retail 82557A08
{
    int nResult = Step_8255B0D8();
    StaticCall_8293D600();
    StaticCall_8293EBD8();
    return nResult;
}

int ShutdownTail_82557B00() // retail 82557B00
{
    int nResult = Step_8255B478();
    StaticCall_8293D600();
    StaticCall_8293EBD8();
    return nResult;
}

int ShutdownTail_82557CD8() // retail 82557CD8
{
    int nResult = Step_8255B860();
    StaticCall_8293D600();
    StaticCall_8293EBD8();
    return nResult;
}
