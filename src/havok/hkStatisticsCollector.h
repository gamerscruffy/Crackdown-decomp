// Raw-offset view of Havok's hkStatisticsCollector as used by the calcContentStatistics overrides.
// Slot 0 (+0x00) beginObject(name, kind, object), slot 1 (+0x04) addArray(name, elemSize, data, size, capacity),
// slot 2 (+0x08) addChildObject(name, kind, child), slot 5 (+0x14) endObject().
#ifndef HKSTATISTICSCOLLECTOR_H
#define HKSTATISTICSCOLLECTOR_H

inline void hkStatCollector_BeginObject(char* pColl, const char* pName, int nKind, char* pObject)
{
    (*(void (**)(char*, const char*, int, char*))*(int*)pColl)(pColl, pName, nKind, pObject);
}

inline void hkStatCollector_AddArray(char* pColl, const char* pName, int nElemSize, int pData, int nSize, unsigned nCapacity)
{
    (*(void (**)(char*, const char*, int, int, int, unsigned))(*(int*)pColl + 4))(pColl, pName, nElemSize, pData, nSize, nCapacity);
}

inline void hkStatCollector_AddChildObject(char* pColl, const char* pName, int nKind, int pChild)
{
    (*(void (**)(char*, const char*, int, int))(*(int*)pColl + 8))(pColl, pName, nKind, pChild);
}

inline void hkStatCollector_EndObject(char* pColl)
{
    (*(void (**)(char*))(*(int*)pColl + 0x14))(pColl);
}

#endif
