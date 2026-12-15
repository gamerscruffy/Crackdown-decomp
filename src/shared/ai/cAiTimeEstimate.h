#ifndef CAITIMEESTIMATE_H
#define CAITIMEESTIMATE_H

extern void* sub_82A13D68();  // retail 82A13D68 (creates its singleton on first use)
extern float Glob_82D1FF20;  // retail 82D1FF20: running estimated AI time
extern float Glob_82D30FE8[]; // retail 82D30FE8: estimated cost per AI job

// Inlined copy of retail 82163F88.
static __forceinline void AddEstimatedAiTime(int nJob)
{
    float fCost = Glob_82D30FE8[nJob];
    sub_82A13D68();
    Glob_82D1FF20 += fCost;
}

#endif // CAITIMEESTIMATE_H
