// PROVISIONAL class: the small AI-side link embedded in props (doors) at +0 vtable, +4 AI object. Retail code lives in
// cAiManager.h-including headers (82161xxx..82162xxx). Names are provisional.
#ifndef CAIOBSTACLEHOLDER_H
#define CAIOBSTACLEHOLDER_H

class cAiObstacleObject
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void Deactivate(); // slot 24 (+0x60)
};

class cAiObstacleHolder
{
public:
    bool Register();   // retail 821616C8: acquire the AI object from the manager
    void Unregister(); // retail 82161760

    // vtable at retail 8207BEA8; PROVISIONAL names for the first two slots.
    virtual void Virtual_00(); // retail 82161FB8: acquire a type 2 AI object
    virtual void Virtual_04(); // retail 82162028: release it
    virtual void Activate();   // retail 82162098: add to Kynapse and count it

    void Unknown82162110(); // retail 82162110 PROVISIONAL name (non-virtual here; follows Activate): removes the AI object from Kynapse and uncounts it

    cAiObstacleObject* m_pObject;    // +0x04
};

#endif // CAIOBSTACLEHOLDER_H
