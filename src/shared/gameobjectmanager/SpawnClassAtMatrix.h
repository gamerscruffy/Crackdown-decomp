#pragma once
// Spawns an object of a class at a transform; owner module unknown.
class cNonGameBase;
namespace Fun_Runtime { class cClass; struct Mtx; }

extern cNonGameBase* SpawnClassAtMatrix(Fun_Runtime::cClass* pClass, const char* pName, const Fun_Runtime::Mtx& m, int a,
    bool b, int c, int d, int e, float f); // retail 8213B9D8 PROVISIONAL name
