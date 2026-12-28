// Original file unknown (PROVISIONAL, sits just before cNavigationManager.cpp's code): XML attribute helpers and the
// load/save members of the routes-graph nodes. Function, class and member names are PROVISIONAL; only the XML names
// are retail strings.
#include <xtl.h>
#include <cstdlib>
#include <string>
#include <ostream>
#include <vector>
#include "../../fundamental/Memory.h"

class cXmlReader;

extern std::string ReadElementText(cXmlReader* pReader, const char* pName); // retail 821C0448
extern bool g_bXmlLoadOk; // retail 82BAAA44

// retail 821C0778
float ReadFloat(cXmlReader* pReader, const char* pName)
{
    return (float)atof(ReadElementText(pReader, pName).c_str());
}

// retail 821C07E0
std::string ReadString(cXmlReader* pReader, const char* pName)
{
    return ReadElementText(pReader, pName).c_str();
}

static void WriteIndent(std::ostream& out, int nIndent)
{
    for (unsigned int i = nIndent; i != 0; --i)
        out << "\t";
}

// retail 821C0850
void WriteAttribute(std::ostream& out, int nIndent, const char* pName, int nValue)
{
    WriteIndent(out, nIndent);
    out << pName;
    out << "=";
    out << nValue;
    out << '\n';
    out.flush();
}

// retail 821C08D8
void WriteAttribute(std::ostream& out, int nIndent, const char* pName, float fValue)
{
    WriteIndent(out, nIndent);
    out << pName;
    out << "=";
    out << fValue;
    out << '\n';
    out.flush();
}

// retail 821C0968
void WriteAttribute(std::ostream& out, int nIndent, const char* pName, const std::string& value)
{
    WriteIndent(out, nIndent);
    out << pName;
    out << "=";
    out << std::string(value);
    out << '\n';
    out.flush();
}

// +4 index in the spatial graph, +6 flags
class cStandInGraphNode
{
public:
    bool LoadIndex(cXmlReader* pReader); // retail 821C70A8
    bool Load(cXmlReader* pReader);
    void Save(std::ostream& out);
    char m_Unknown00[4];
    unsigned short m_nSpatialGraphIndex;
    unsigned short m_nFlags;
};

extern bool g_bXmlSkipRoadFlags; // retail 82BAA60B

// retail 821C70A8
bool cStandInGraphNode::LoadIndex(cXmlReader* pReader)
{
    m_nSpatialGraphIndex = (unsigned short)atoi(ReadElementText(pReader, "SpatialGraphIndex").c_str());
    return g_bXmlLoadOk;
}

// retail 821C8600
bool cStandInGraphNode::Load(cXmlReader* pReader)
{
    m_nSpatialGraphIndex = (unsigned short)atoi(ReadElementText(pReader, "SpatialGraphIndex").c_str());
    if (atoi(ReadElementText(pReader, "IsEnabled").c_str()) == 1)
        m_nFlags |= 0x10;
    else
        m_nFlags &= ~0x10;
    if (!g_bXmlSkipRoadFlags)
    {
        if (atoi(ReadElementText(pReader, "HasCentralBarrier").c_str()) == 1)
            m_nFlags |= 0x1000;
        else
            m_nFlags &= ~0x1000;
        if (atoi(ReadElementText(pReader, "IsOnBridge").c_str()) == 1)
            m_nFlags |= 0x100;
        else
            m_nFlags &= ~0x100;
        if (atoi(ReadElementText(pReader, "IsFlaggedSlipRoad").c_str()) == 1)
            m_nFlags |= 0x2000;
        else
            m_nFlags &= ~0x2000;
    }
    return g_bXmlLoadOk;
}

// retail 821C8808
void cStandInGraphNode::Save(std::ostream& out)
{
    out << "SpatialGraphIndex=" << m_nSpatialGraphIndex << '\n';
    out.flush();
    out << "IsEnabled=" << ((m_nFlags & 0x10) != 0);
    out << "HasCentralBarrier=" << ((m_nFlags & 0x1000) != 0);
    out << "IsOnBridge=" << ((m_nFlags & 0x100) != 0);
    out << "IsFlaggedSlipRoad=" << ((m_nFlags & 0x2000) != 0);
}

class cStandInAgilityNode : public cStandInGraphNode
{
public:
    bool Load(cXmlReader* pReader);
    void Save(std::ostream& out);
    float m_fAgilityRequirement;
};

// retail 821C97E8
bool cStandInAgilityNode::Load(cXmlReader* pReader)
{
    if (!cStandInGraphNode::Load(pReader))
        return false;
    m_fAgilityRequirement = (float)atof(ReadElementText(pReader, "AgilityRequirement").c_str());
    return g_bXmlLoadOk;
}

// retail 821C9888
void cStandInAgilityNode::Save(std::ostream& out)
{
    cStandInGraphNode::Save(out);
    out << "AgilityRequirement=" << m_fAgilityRequirement << '\n';
    out.flush();
}

class cStandInSphereNode
{
public:
    bool Load(cXmlReader* pReader);
    void Save(std::ostream& out, int nIndent);
    char m_Unknown00[0xC];
    float m_fPositionX;
    float m_fPositionY;
    float m_fPositionZ;
    float m_fRadius;
};

// retail 821CA498: the file stores Y one unit (82071E8C) below the node
bool cStandInSphereNode::Load(cXmlReader* pReader)
{
    m_fPositionX = ReadFloat(pReader, "PositionX");
    m_fPositionY = ReadFloat(pReader, "PositionY");
    m_fPositionZ = ReadFloat(pReader, "PositionZ");
    m_fPositionY += 1.0f;
    m_fRadius = ReadFloat(pReader, "Radius");
    return g_bXmlLoadOk;
}

// retail 821CA5B8
void cStandInSphereNode::Save(std::ostream& out, int nIndent)
{
    WriteAttribute(out, nIndent, "PositionX", m_fPositionX);
    WriteAttribute(out, nIndent, "PositionY", m_fPositionY - 1.0f);
    WriteAttribute(out, nIndent, "PositionZ", m_fPositionZ);
    WriteAttribute(out, nIndent, "Radius", m_fRadius);
}

struct sStandInNodeRecord
{
    unsigned char m_nType;
    unsigned int m_nA, m_nB, m_nC;
};

class cStandInPoiNode : public cStandInSphereNode
{
public:
    bool Load(cXmlReader* pReader);
    void Save(std::ostream& out, int nIndent);
    std::string m_ScriptName; // +0x1C
    float m_fDuration;        // +0x38
    float m_fFOVAngle;        // +0x3C
    float m_fDirectionX;      // +0x40
    float m_fDirectionY;
    float m_fDirectionZ;
};

extern char Vtbl_8207F778[]; // retail 8207F778 (cStandInSphereNode vtable)
extern char Vtbl_8207FB84[]; // retail 8207FB84 (cStandInPoiNode vtable)
extern const float g_fChildNoiseDefault_82BAC840; // retail 82BAC830 + 0x10
extern const float g_fPoiDefault_82BAC844;        // retail 82BAC830 + 0x14

// retail 821CA038 - cStandInPoiNode constructor (PROVISIONAL free-function form: object, parent fields +4 / +8)
void sub_821CA038(void* pThis, unsigned int nParentField4, unsigned int nParentField8)
{
    cStandInPoiNode* pNode = (cStandInPoiNode*)pThis;
    unsigned int* pWords = (unsigned int*)pThis;
    pWords[2] = nParentField8;
    pWords[1] = nParentField4;
    *(char**)pThis = Vtbl_8207F778;
    pNode->m_fPositionX = g_fChildNoiseDefault_82BAC840;
    pNode->m_fPositionY = g_fChildNoiseDefault_82BAC840;
    pNode->m_fPositionZ = g_fChildNoiseDefault_82BAC840;
    *(char**)pThis = Vtbl_8207FB84;
    pNode->m_fRadius = g_fPoiDefault_82BAC844;
    new (&pNode->m_ScriptName) std::string("");
    pNode->m_fDuration = g_fChildNoiseDefault_82BAC840;
    pNode->m_fFOVAngle = g_fChildNoiseDefault_82BAC840;
    pNode->m_fDirectionX = g_fChildNoiseDefault_82BAC840;
    pNode->m_fDirectionY = g_fChildNoiseDefault_82BAC840;
    pNode->m_fDirectionZ = g_fChildNoiseDefault_82BAC840;
}

// retail 821CA0F0
bool cStandInPoiNode::Load(cXmlReader* pReader)
{
    if (!cStandInSphereNode::Load(pReader))
        return false;
    m_ScriptName.assign(ReadString(pReader, "ScriptName"), 0, std::string::npos);
    m_fDuration = ReadFloat(pReader, "Duration");
    m_fDirectionX = ReadFloat(pReader, "DirectionX");
    m_fDirectionY = ReadFloat(pReader, "DirectionY");
    m_fDirectionZ = ReadFloat(pReader, "DirectionZ");
    m_fFOVAngle = ReadFloat(pReader, "FOVAngle");
    return g_bXmlLoadOk;
}

// retail 821CA320
void cStandInPoiNode::Save(std::ostream& out, int nIndent)
{
    cStandInSphereNode::Save(out, nIndent);
    WriteAttribute(out, nIndent, "ScriptName", m_ScriptName);
    WriteAttribute(out, nIndent, "Duration", m_fDuration);
    WriteAttribute(out, nIndent, "DirectionX", m_fDirectionX);
    WriteAttribute(out, nIndent, "DirectionY", m_fDirectionY);
    WriteAttribute(out, nIndent, "DirectionZ", m_fDirectionZ);
    WriteAttribute(out, nIndent, "FOVAngle", m_fFOVAngle);
}

class cStandInChildPoiNode : public cStandInPoiNode
{
public:
    bool Load(cXmlReader* pReader);
    void Save(std::ostream& out, int nIndent);
    int m_nChildID;  // +0x4C
    float m_fNoise;  // +0x50
};

// retail 821C9968
bool cStandInChildPoiNode::Load(cXmlReader* pReader)
{
    // ORIGINAL BUG: ChildID is parsed and thrown away
    atoi(ReadElementText(pReader, "ChildID").c_str());
    if (!cStandInPoiNode::Load(pReader))
        return false;
    m_fNoise = ReadFloat(pReader, "Noise");
    return g_bXmlLoadOk;
}

// retail 821C9AA0
void cStandInChildPoiNode::Save(std::ostream& out, int nIndent)
{
    WriteAttribute(out, nIndent, "ChildID", m_nChildID);
    cStandInPoiNode::Save(out, nIndent);
    WriteAttribute(out, nIndent, "Noise", m_fNoise);
}

// POI node with a child list: a custom vector (first +4, last +8, end of storage +0xC)
struct sStandInChildList
{
    char m_Unknown00[4];
    cStandInChildPoiNode* m_pFirst;
    cStandInChildPoiNode* m_pLast;
    cStandInChildPoiNode* m_pEnd;
    int size() const { return m_pFirst == 0 ? 0 : (int)(m_pLast - m_pFirst); }
};

// the children are saved through vtable slot 2
struct sStandInSaveVirtual
{
    virtual void Unknown00();
    virtual void Unknown04();
    virtual void Save(std::ostream& out, int nIndent);
};

class cStandInParentPoiNode : public cStandInPoiNode
{
public:
    void Save(std::ostream& out, int nIndent);
    sStandInChildList m_Children; // +0x4C
};

// retail 821C9CE8
void cStandInParentPoiNode::Save(std::ostream& out, int nIndent)
{
    cStandInPoiNode::Save(out, nIndent);
    if (m_Children.size() == 0)
        return;
    WriteAttribute(out, nIndent, "NumChildNodes", m_Children.size());
    for (cStandInChildPoiNode* p = m_Children.m_pFirst; p != m_Children.m_pLast; ++p)
    {
        out << "ChildNodeBegin" << std::endl;
        ((sStandInSaveVirtual*)p)->Save(out, nIndent + 1);
        out << "ChildNodeEnd" << std::endl;
    }
}

class cStandInRoadNodeLink : public cStandInGraphNode
{
public:
    bool Load(cXmlReader* pReader);
    void Save(std::ostream& out);
    unsigned short m_nRoadNodeIndex;
    unsigned short m_nRadius; // 1/128 units
};

// retail 821C71A0
bool cStandInRoadNodeLink::Load(cXmlReader* pReader)
{
    if (!LoadIndex(pReader))
        return false;
    m_nRoadNodeIndex = (unsigned short)atoi(ReadElementText(pReader, "RoadNodeIndex").c_str());
    float fRadius = (float)atof(ReadElementText(pReader, "Radius").c_str());
    m_nRadius = (unsigned short)(fRadius * 128.0f);
    return g_bXmlLoadOk;
}

// retail 821C72A8
void cStandInRoadNodeLink::Save(std::ostream& out)
{
    out << "SpatialGraphIndex=" << m_nSpatialGraphIndex << '\n';
    out.flush();
    out << "RoadNodeIndex=" << m_nRoadNodeIndex << '\n';
    out.flush();
    out << "Radius=" << m_nRadius * 0.0078125f << '\n';
    out.flush();
}

class cStandInSpeedLimitNode : public cStandInGraphNode
{
public:
    bool Load(cXmlReader* pReader);
    unsigned char m_nSpeedLimit;
};

// retail 821C8F68
bool cStandInSpeedLimitNode::Load(cXmlReader* pReader)
{
    if (!cStandInGraphNode::Load(pReader))
        return false;
    m_nSpeedLimit = (unsigned char)(__int64)(float)atof(ReadElementText(pReader, "SpeedLimit").c_str());
    return g_bXmlLoadOk;
}

class cStandInGuidNode : public cStandInGraphNode
{
public:
    bool Load(cXmlReader* pReader);
    int m_nGUID[4];
};

// retail 821C8BE0
bool cStandInGuidNode::Load(cXmlReader* pReader)
{
    if (!cStandInGraphNode::Load(pReader))
        return false;
    m_nGUID[0] = atoi(ReadElementText(pReader, "GUID0").c_str());
    m_nGUID[1] = atoi(ReadElementText(pReader, "GUID1").c_str());
    m_nGUID[2] = atoi(ReadElementText(pReader, "GUID2").c_str());
    m_nGUID[3] = atoi(ReadElementText(pReader, "GUID3").c_str());
    return g_bXmlLoadOk;
}

class cStandInTrafficControlNode : public cStandInGraphNode
{
public:
    bool Load(cXmlReader* pReader);
    void Save(std::ostream& out);
    unsigned int m_nTrafficControlType;
    int m_nLocalID;
    unsigned __int64 m_nTCEGUID;
};

extern unsigned __int64 g_nNextTCEGUID; // retail 82D33368

// retail 821C9310
bool cStandInTrafficControlNode::Load(cXmlReader* pReader)
{
    if (!cStandInGraphNode::Load(pReader))
        return false;
    m_nTrafficControlType = atoi(ReadElementText(pReader, "TrafficControlType").c_str());
    m_nLocalID = atoi(ReadElementText(pReader, "LocalID").c_str());
    // the GUIDs are parsed and thrown away
    atoi(ReadElementText(pReader, "GUID0").c_str());
    atoi(ReadElementText(pReader, "GUID1").c_str());
    atoi(ReadElementText(pReader, "GUID2").c_str());
    atoi(ReadElementText(pReader, "GUID3").c_str());
    m_nTCEGUID = _atoi64(ReadElementText(pReader, "TCEGUID").c_str());
    // ORIGINAL BUG: the TCEGUID just read is overwritten with a running counter
    m_nTCEGUID = g_nNextTCEGUID++;
    return g_bXmlLoadOk;
}

// retail 821C9558
void cStandInTrafficControlNode::Save(std::ostream& out)
{
    cStandInGraphNode::Save(out);
    out << "TrafficControlType=" << m_nTrafficControlType << '\n';
    out.flush();
    out << "LocalID=" << m_nLocalID << '\n';
    out.flush();
    out << "GUID0=" << 0 << '\n';
    out.flush();
    out << "GUID1=" << 0 << '\n';
    out.flush();
    out << "GUID2=" << 0 << '\n';
    out.flush();
    out << "GUID3=" << 0 << '\n';
    out.flush();
    out << "TCEGUID=" << m_nTCEGUID << '\n';
    out.flush();
}

class cStandInJunctionNode : public cStandInGraphNode
{
public:
    bool Load(cXmlReader* pReader);
    void Save(std::ostream& out);
    std::vector<int> m_Outgoing; // +0x08
    std::vector<int> m_Incoming; // +0x18
};

// retail 821C7E80
bool cStandInJunctionNode::Load(cXmlReader* pReader)
{
    if (!LoadIndex(pReader))
        return false;
    unsigned int i;
    for (i = atoi(ReadElementText(pReader, "OutgoingCount").c_str()); i != 0; --i)
        m_Outgoing.push_back(atoi(ReadElementText(pReader, "OutgoingID").c_str()));
    for (i = atoi(ReadElementText(pReader, "IncomingCount").c_str()); i != 0; --i)
        m_Incoming.push_back(atoi(ReadElementText(pReader, "IncomingID").c_str()));
    return g_bXmlLoadOk;
}

// retail 821C81F0
void cStandInJunctionNode::Save(std::ostream& out)
{
    out << "SpatialGraphIndex=" << m_nSpatialGraphIndex << '\n';
    out.flush();
    out << "OutgoingCount=" << (int)m_Outgoing.size() << '\n';
    out.flush();
    for (std::vector<int>::iterator it = m_Outgoing.begin(); it != m_Outgoing.end(); ++it)
    {
        out << "OutgoingID=" << *it << '\n';
        out.flush();
    }
    out << "IncomingCount=" << (int)m_Incoming.size() << '\n';
    out.flush();
    for (std::vector<int>::iterator it2 = m_Incoming.begin(); it2 != m_Incoming.end(); ++it2)
    {
        out << "IncomingID=" << *it2 << '\n';
        out.flush();
    }
}

class cAIFileIO // defined in ai/cAIFileIO.cpp (no header yet)
{
public:
    int m_Unknown00;
    HANDLE m_hFile;
    unsigned Read(void* pBuf, unsigned nBytes);
    void WriteU32(unsigned value);
    void WriteFloat(float value);
    void WriteU16(unsigned short value);
    void WriteU8(unsigned char value);
};

static inline unsigned int Swap32(unsigned int v)
{
    return (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000) | (v << 24);
}

// retail 821C8908: the binary (big-file) counterpart of cStandInGraphNode::Load
void LoadBinaryGraphNode(cStandInGraphNode* pNode, cAIFileIO* pFile)
{
    unsigned int nIndex;
    unsigned char nByte = 0;
    pFile->Read(&nIndex, 4);
    pNode->m_nSpatialGraphIndex = (unsigned short)Swap32(nIndex);
    pFile->Read(&nByte, 1);
    if (nByte)
        pNode->m_nFlags |= 0x10;
    else
        pNode->m_nFlags &= ~0x10;
    if (!g_bXmlSkipRoadFlags)
    {
        pFile->Read(&nByte, 1);
        if (nByte == 1)
            pNode->m_nFlags |= 0x1000;
        else
            pNode->m_nFlags &= ~0x1000;
        // this byte is barrier | slipRoad << 4 (see SaveBinaryGraphNode)
        // ORIGINAL BUG: with both set it reads 0x11, so the barrier flag is lost
        if (nByte > 1)
            pNode->m_nFlags |= 0x2000;
        else
            pNode->m_nFlags &= ~0x2000;
        pFile->Read(&nByte, 1);
        if (nByte)
            pNode->m_nFlags |= 0x100;
        else
            pNode->m_nFlags &= ~0x100;
    }
}

// retail 821C8E38
void LoadBinaryGuidNode(cStandInGuidNode* pNode, cAIFileIO* pFile)
{
    LoadBinaryGraphNode(pNode, pFile);
    pFile->Read(pNode->m_nGUID, 16);
    for (int i = 0; i < 4; ++i)
        pNode->m_nGUID[i] = Swap32(pNode->m_nGUID[i]);
}

// retail 821C83C8
void SaveBinaryJunctionNode(cStandInJunctionNode* pNode, cAIFileIO* pFile)
{
    pFile->WriteU32(pNode->m_nSpatialGraphIndex);
    pFile->WriteU32((unsigned)pNode->m_Outgoing.size());
    for (std::vector<int>::iterator it = pNode->m_Outgoing.begin(); it != pNode->m_Outgoing.end(); ++it)
        pFile->WriteU32(*it);
    pFile->WriteU32((unsigned)pNode->m_Incoming.size());
    for (std::vector<int>::iterator it2 = pNode->m_Incoming.begin(); it2 != pNode->m_Incoming.end(); ++it2)
        pFile->WriteU32(*it2);
}

// retail 821C9080
void LoadBinarySpeedLimitNode(cStandInSpeedLimitNode* pNode, cAIFileIO* pFile)
{
    LoadBinaryGraphNode(pNode, pFile);
    union { unsigned int n; float f; } limit;
    pFile->Read(&limit.n, 4);
    limit.n = Swap32(limit.n);
    float fLimit = limit.f;
    if (fLimit > 255.0f)
        fLimit = 255.0f;
    pNode->m_nSpeedLimit = (unsigned char)(__int64)fLimit;
}

// retail 821C9118 (declared before use; SaveBinaryGraphNode is defined below)
void SaveBinaryGraphNode(cStandInGraphNode* pNode, cAIFileIO* pFile);
void SaveBinarySpeedLimitNode(cStandInSpeedLimitNode* pNode, cAIFileIO* pFile)
{
    SaveBinaryGraphNode(pNode, pFile);
    pFile->WriteFloat((float)pNode->m_nSpeedLimit);
}

// retail 821C96B8
void LoadBinaryTrafficControlNode(cStandInTrafficControlNode* pNode, cAIFileIO* pFile)
{
    LoadBinaryGraphNode(pNode, pFile);
    unsigned short nType = 0;
    pFile->Read(&nType, 2);
    pNode->m_nTrafficControlType = (unsigned short)((nType << 8) | (nType >> 8));
    pFile->Read(&pNode->m_nLocalID, 4);
    unsigned __int64 nGUID = g_nNextTCEGUID++;
    pNode->m_nLocalID = Swap32(pNode->m_nLocalID);
    pNode->m_nTCEGUID = nGUID;
}

// retail 821C8A50
void SaveBinaryGraphNode(cStandInGraphNode* pNode, cAIFileIO* pFile)
{
    pFile->WriteU32(pNode->m_nSpatialGraphIndex);
    pFile->WriteU8((pNode->m_nFlags & 0x10) != 0);
    unsigned char nRoad = 0;
    if (pNode->m_nFlags & 0x1000)
        nRoad = 1;
    if (pNode->m_nFlags & 0x2000)
        nRoad |= 0x10;
    pFile->WriteU8(nRoad);
    pFile->WriteU8((pNode->m_nFlags & 0x100) != 0);
}

// retail 821C7128
void LoadBinaryIndex(cStandInGraphNode* pNode, cAIFileIO* pFile)
{
    unsigned int nIndex;
    pFile->Read(&nIndex, 4);
    pNode->m_nSpatialGraphIndex = (unsigned short)Swap32(nIndex);
}

// retail 821C7190
void SaveBinaryIndex(cStandInGraphNode* pNode, cAIFileIO* pFile)
{
    pFile->WriteU32(pNode->m_nSpatialGraphIndex);
}

// PROVISIONAL name: mirrors LoadBinaryRoadNodeLink
// retail 821C7448
void SaveBinaryRoadNodeLink(cStandInRoadNodeLink* pNode, cAIFileIO* pFile)
{
    SaveBinaryIndex(pNode, pFile);
    pFile->WriteU32(pNode->m_nRoadNodeIndex);
    pFile->WriteFloat((float)pNode->m_nRadius * (1.0f / 128.0f));
}

// retail 821C80A0
void LoadBinaryJunctionNode(cStandInJunctionNode* pNode, cAIFileIO* pFile)
{
    LoadBinaryIndex(pNode, pFile);
    unsigned int nCount = 0;
    unsigned int i;
    int nID;
    pFile->Read(&nCount, 4);
    nCount = Swap32(nCount);
    for (i = 0; i != nCount; ++i)
    {
        pFile->Read(&nID, 4);
        nID = Swap32(nID);
        pNode->m_Outgoing.push_back(nID);
    }
    pFile->Read(&nCount, 4);
    nCount = Swap32(nCount);
    for (i = 0; i != nCount; ++i)
    {
        pFile->Read(&nID, 4);
        nID = Swap32(nID);
        pNode->m_Incoming.push_back(nID);
    }
}

// retail 821C7380
void LoadBinaryRoadNodeLink(cStandInRoadNodeLink* pNode, cAIFileIO* pFile)
{
    LoadBinaryIndex(pNode, pFile);
    unsigned int nRoadNodeIndex;
    pFile->Read(&nRoadNodeIndex, 4);
    pNode->m_nRoadNodeIndex = (unsigned short)Swap32(nRoadNodeIndex);
    union { unsigned int n; float f; } radius;
    pFile->Read(&radius.n, 4);
    radius.n = Swap32(radius.n);
    pNode->m_nRadius = (unsigned short)(__int64)(radius.f * 128.0f);
}

// retail 821C9760
void SaveBinaryTrafficControlNode(cStandInTrafficControlNode* pNode, cAIFileIO* pFile)
{
    SaveBinaryGraphNode(pNode, pFile);
    pFile->WriteU16((unsigned short)pNode->m_nTrafficControlType);
    pFile->WriteU32(pNode->m_nLocalID);
}

// retail 821C98F8
void LoadBinaryAgilityNode(cStandInAgilityNode* pNode, cAIFileIO* pFile)
{
    LoadBinaryGraphNode(pNode, pFile);
    unsigned int* pValue = (unsigned int*)&pNode->m_fAgilityRequirement;
    pFile->Read(pValue, 4);
    *pValue = Swap32(*pValue);
}

class cStandInPedestrianNode : public cStandInGraphNode
{
public:
    bool Load(cXmlReader* pReader);
    float m_fRadius;
    unsigned short m_nCrossing[8]; // +0x0C
    unsigned char m_nCrossingCount;
};

// retail 821C6C40
bool cStandInPedestrianNode::Load(cXmlReader* pReader)
{
    if (!LoadIndex(pReader))
        return false;
    m_fRadius = (float)atof(ReadElementText(pReader, "Radius").c_str());
    m_nCrossingCount = (unsigned char)atoi(ReadElementText(pReader, "PedestrianCrossingIndices").c_str());
    for (unsigned int i = 0; i < m_nCrossingCount; ++i)
        m_nCrossing[i] = (unsigned short)atoi(ReadElementText(pReader, "PedestrianCrossingIndex").c_str());
    return g_bXmlLoadOk;
}

// retail 821C6E10
void LoadBinaryPedestrianNode(cStandInPedestrianNode* pNode, cAIFileIO* pFile)
{
    LoadBinaryIndex(pNode, pFile);
    union { unsigned int n; float f; } radius;
    pFile->Read(&radius.n, 4);
    unsigned int nCount = 0;
    radius.n = Swap32(radius.n);
    pNode->m_fRadius = radius.f;
    pFile->Read(&nCount, 4);
    pNode->m_nCrossingCount = (unsigned char)Swap32(nCount);
    for (unsigned int i = 0; i < pNode->m_nCrossingCount; ++i)
    {
        unsigned int nIndex;
        pFile->Read(&nIndex, 4);
        pNode->m_nCrossing[i] = (unsigned short)Swap32(nIndex);
    }
}

// retail 821C6F08
void SaveBinaryPedestrianNode(cStandInPedestrianNode* pNode, cAIFileIO* pFile)
{
    pFile->WriteU32(pNode->m_nSpatialGraphIndex);
    pFile->WriteFloat(pNode->m_fRadius);
    pFile->WriteU32(pNode->m_nCrossingCount);
    for (int i = 0; i < pNode->m_nCrossingCount; ++i)
        pFile->WriteU32(pNode->m_nCrossing[i]);
}

class cStandInLaneNode : public cStandInGraphNode
{
public:
    bool Load(cXmlReader* pReader);
    unsigned short m_nForwards[3]; // +0x08
    unsigned char m_nForwardCount; // +0x0E
    unsigned short m_nBackwards[3]; // +0x10
    unsigned char m_nBackwardCount; // +0x16
    unsigned short m_nPedestrians[4]; // +0x18
    unsigned char m_nPedestrianCount; // +0x20
    unsigned short m_nRoadWidth; // +0x22
};

// retail 821C7550
bool cStandInLaneNode::Load(cXmlReader* pReader)
{
    if (!LoadIndex(pReader))
        return false;
    m_nForwardCount = (unsigned char)atoi(ReadElementText(pReader, "LaneNodesInCrossSectionForwards").c_str());
    for (unsigned int i = 0; i < m_nForwardCount; ++i)
        m_nForwards[i] = (unsigned short)atoi(ReadElementText(pReader, "LaneNodeIndex").c_str());
    m_nBackwardCount = (unsigned char)atoi(ReadElementText(pReader, "LaneNodesInCrossSectionBackwards").c_str());
    for (unsigned int i = 0; i < m_nBackwardCount; ++i)
        m_nBackwards[i] = (unsigned short)atoi(ReadElementText(pReader, "LaneNodeIndex").c_str());
    m_nPedestrianCount = (unsigned char)atoi(ReadElementText(pReader, "PedestrianNodesInCrossSection").c_str());
    for (unsigned int i = 0; i < m_nPedestrianCount; ++i)
        m_nPedestrians[i] = (unsigned short)atoi(ReadElementText(pReader, "PedestrianNodeIndex").c_str());
    m_nRoadWidth = (unsigned short)((float)atof(ReadElementText(pReader, "RoadWidth").c_str()) * 128.0f);
    return g_bXmlLoadOk;
}

static inline unsigned char ReadCountedIndices(unsigned short* pOut, cAIFileIO* pFile)
{
    unsigned int nCount = 0;
    pFile->Read(&nCount, 4);
    nCount = Swap32(nCount);
    unsigned char nStored = (unsigned char)nCount;
    for (unsigned int i = 0; i < nStored; ++i)
    {
        unsigned int nIndex;
        pFile->Read(&nIndex, 4);
        pOut[i] = (unsigned short)Swap32(nIndex);
    }
    return nStored;
}

// retail 821C7900
void LoadBinaryLaneNode(cStandInLaneNode* pNode, cAIFileIO* pFile)
{
    LoadBinaryIndex(pNode, pFile);
    pNode->m_nForwardCount = ReadCountedIndices(pNode->m_nForwards, pFile);
    pNode->m_nBackwardCount = ReadCountedIndices(pNode->m_nBackwards, pFile);
    pNode->m_nPedestrianCount = ReadCountedIndices(pNode->m_nPedestrians, pFile);
    union { unsigned int n; float f; } width;
    pFile->Read(&width.n, 4);
    width.n = Swap32(width.n);
    pNode->m_nRoadWidth = (unsigned short)(width.f * 128.0f);
}

// retail 821C7BC0
void SaveBinaryLaneNode(cStandInLaneNode* pNode, cAIFileIO* pFile)
{
    pFile->WriteU32(pNode->m_nSpatialGraphIndex);
    pFile->WriteU32(pNode->m_nForwardCount);
    for (unsigned int i = 0; i < pNode->m_nForwardCount; ++i)
        pFile->WriteU32(pNode->m_nForwards[i]);
    pFile->WriteU32(pNode->m_nBackwardCount);
    for (unsigned int i = 0; i < pNode->m_nBackwardCount; ++i)
        pFile->WriteU32(pNode->m_nBackwards[i]);
    pFile->WriteU32(pNode->m_nPedestrianCount);
    for (unsigned int i = 0; i < pNode->m_nPedestrianCount; ++i)
        pFile->WriteU32(pNode->m_nPedestrians[i]);
    pFile->WriteFloat(pNode->m_nRoadWidth * (1.0f / 128.0f));
}

// Patrol-route record (name and class PROVISIONAL)
class cStandInPatrolRoute
{
public:
    bool Load(cXmlReader* pReader);
    int m_Unknown00[7];
    int m_nIndex; // +0x1C
    bool m_bLooping; // +0x20
    bool m_bForwardDirection; // +0x21
    std::string m_Name; // +0x24
};

// retail 821C6430
bool cStandInPatrolRoute::Load(cXmlReader* pReader)
{
    m_Name = std::string(ReadElementText(pReader, "Name").c_str());
    m_bLooping = atoi(ReadElementText(pReader, "Looping").c_str()) == 1;
    m_bForwardDirection = atoi(ReadElementText(pReader, "ForwardDirection").c_str()) == 1;
    return g_bXmlLoadOk;
}

// retail 821C6728
void SaveBinaryPatrolRoute(cStandInPatrolRoute* pRoute, cAIFileIO* pFile)
{
    pFile->WriteU16((unsigned short)pRoute->m_nIndex);
    pFile->WriteU32(pRoute->m_Name.size());
    DWORD nWritten;
    WriteFile(pFile->m_hFile, pRoute->m_Name.c_str(), pRoute->m_Name.size(), &nWritten, 0);
    WriteFile(pFile->m_hFile, &pRoute->m_bLooping, 1, &nWritten, 0);
    WriteFile(pFile->m_hFile, &pRoute->m_bForwardDirection, 1, &nWritten, 0);
}

// retail 821C5B68 PROVISIONAL name: route header, then the 0x5C-byte point records in [+0x54,+0x58)
void SaveBinaryPatrolRouteFull_821C5B68(cStandInPatrolRoute* pRoute, cAIFileIO* pFile)
{
    char* pThis = reinterpret_cast<char*>(pRoute);
    SaveBinaryPatrolRoute(pRoute, pFile);
    char* pBegin = *reinterpret_cast<char**>(pThis + 0x54);
    char* pEnd = *reinterpret_cast<char**>(pThis + 0x58);
    pFile->WriteU32(pBegin ? (unsigned int)((pEnd - pBegin) / 0x5C) : 0);
    for (char* pPoint = *reinterpret_cast<char**>(pThis + 0x54); pPoint != *reinterpret_cast<char**>(pThis + 0x58); pPoint += 0x5C)
        ((void (*)(void*, cAIFileIO*))(*reinterpret_cast<void***>(pPoint))[3])(pPoint, pFile);
}

// retail 821BFC00 PROVISIONAL name (generic-route counterpart of 821C5B68): route header, then the 0x1C-byte node records
// in [+0x54,+0x58), each saved through vslot 3.
void SaveBinaryGenericRouteFull_821BFC00(cStandInPatrolRoute* pRoute, cAIFileIO* pFile)
{
    char* pThis = reinterpret_cast<char*>(pRoute);
    SaveBinaryPatrolRoute(pRoute, pFile);
    char* pBegin = *reinterpret_cast<char**>(pThis + 0x54);
    char* pEnd = *reinterpret_cast<char**>(pThis + 0x58);
    pFile->WriteU32(pBegin ? (unsigned int)((pEnd - pBegin) / 0x1C) : 0);
    for (char* pNode = *reinterpret_cast<char**>(pThis + 0x54); pNode != *reinterpret_cast<char**>(pThis + 0x58); pNode += 0x1C)
        ((void (*)(void*, cAIFileIO*))(*reinterpret_cast<void***>(pNode))[3])(pNode, pFile);
}

struct sStandInVector4 { float x, y, z, w; };
struct sStandInRoutePoint { int m_Unknown00[3]; float x, y, z; };

// Route with indexed points; slots 18/19 (PROVISIONAL)
class cStandInPointList
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17();
    virtual unsigned int GetNumPoints();
    virtual sStandInRoutePoint* GetPoint(unsigned int nPoint);
    unsigned int FindNearestPoint(sStandInVector4 vPosition);
    float GetNearestDistanceSquared(sStandInVector4 vPosition);
};

// retail 821C6A30
unsigned int cStandInPointList::FindNearestPoint(sStandInVector4 vPosition)
{
    unsigned int nBest = 0;
    float fBest = 9999999.0f;
    for (unsigned int i = 0; i < GetNumPoints(); ++i)
    {
        sStandInRoutePoint* pPoint = GetPoint(i);
        float dx = pPoint->x - vPosition.x, dy = pPoint->y - vPosition.y, dz = pPoint->z - vPosition.z;
        float fDistance = dx * dx + dy * dy + dz * dz;
        if (fDistance < fBest)
        {
            fBest = fDistance;
            nBest = i;
        }
    }
    return nBest;
}

// retail 821C6B30
float cStandInPointList::GetNearestDistanceSquared(sStandInVector4 vPosition)
{
    float fBest = 9999999.0f;
    for (unsigned int i = 0; i < GetNumPoints(); ++i)
    {
        sStandInRoutePoint* pPoint = GetPoint(i);
        float dx = pPoint->x - vPosition.x, dy = pPoint->y - vPosition.y, dz = pPoint->z - vPosition.z;
        float fDistance = dx * dx + dy * dy + dz * dz;
        if (fDistance < fBest)
            fBest = fDistance;
    }
    return fBest;
}

// retail 821C6FC8
void LoadBinaryNodeRecord(sStandInNodeRecord* pRecord, cAIFileIO* pFile)
{
    pFile->Read(&pRecord->m_nA, 4);
    pRecord->m_nA = Swap32(pRecord->m_nA);
    pFile->Read(&pRecord->m_nB, 4);
    pRecord->m_nB = Swap32(pRecord->m_nB);
    pFile->Read(&pRecord->m_nC, 4);
    pRecord->m_nC = Swap32(pRecord->m_nC);
    unsigned char nType;
    pFile->Read(&nType, 1);
    pRecord->m_nType = nType;
}

// retail 821CA538
bool LoadBinarySphereNode(cStandInSphereNode* pNode, cAIFileIO* pFile)
{
    pFile->Read(&pNode->m_fPositionX, 4);
    pFile->Read(&pNode->m_fPositionY, 4);
    pFile->Read(&pNode->m_fPositionZ, 4);
    pNode->m_fPositionY += 0.9f;
    pFile->Read(&pNode->m_fRadius, 4);
    return g_bXmlLoadOk;
}

// retail 821CA648
void SaveBinarySphereNode(cStandInSphereNode* pNode, cAIFileIO* pFile)
{
    pFile->WriteFloat(pNode->m_fPositionX);
    pFile->WriteFloat(pNode->m_fPositionY - 0.9f);
    pFile->WriteFloat(pNode->m_fPositionZ);
    pFile->WriteFloat(pNode->m_fRadius);
}

// retail 821CA1E0
bool LoadBinaryPoiNode(cStandInPoiNode* pNode, cAIFileIO* pFile)
{
    if (!LoadBinarySphereNode(pNode, pFile))
        return false;
    unsigned int nLength = 0;
    pFile->Read(&nLength, 4);
    if (nLength)
    {
        char* pName = new((eMemType)38, "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\navigationmanager\\RouteNode/cPatrolRouteNode.cpp", 90) char[nLength + 1];
        pFile->Read(pName, nLength);
        pName[nLength] = 0;
        pNode->m_ScriptName = std::string(pName, nLength);
        delete[] pName;
    }
    pFile->Read(&pNode->m_fDuration, 4);
    pFile->Read(&pNode->m_fDirectionX, 4);
    pFile->Read(&pNode->m_fDirectionY, 4);
    pFile->Read(&pNode->m_fDirectionZ, 4);
    pFile->Read(&pNode->m_fFOVAngle, 4);
    return g_bXmlLoadOk;
}

// retail 821CA3D8
void SaveBinaryPoiNode(cStandInPoiNode* pNode, cAIFileIO* pFile)
{
    SaveBinarySphereNode(pNode, pFile);
    unsigned int nLength = pNode->m_ScriptName.size();
    pFile->WriteU32(nLength);
    if (nLength)
    {
        DWORD nWritten;
        WriteFile(pFile->m_hFile, std::string(pNode->m_ScriptName).c_str(), pNode->m_ScriptName.size(), &nWritten, 0);
    }
    pFile->WriteFloat(pNode->m_fDuration);
    pFile->WriteFloat(pNode->m_fDirectionX);
    pFile->WriteFloat(pNode->m_fDirectionY);
    pFile->WriteFloat(pNode->m_fDirectionZ);
    pFile->WriteFloat(pNode->m_fFOVAngle);
}

// retail 821C9A18
bool LoadBinaryChildPoiNode(cStandInChildPoiNode* pNode, cAIFileIO* pFile)
{
    // ORIGINAL BUG: the child ID is read and thrown away, and the noise is read without a byte swap
    int nChildID = 0;
    pFile->Read(&nChildID, 4);
    if (!LoadBinaryPoiNode(pNode, pFile))
        return false;
    pFile->Read(&pNode->m_fNoise, 4);
    return g_bXmlLoadOk;
}

extern void sub_821D3138(sStandInChildList* pList); // retail 821D3138 (clears the child list)
extern void sub_821D2FB8(sStandInChildList* pList, unsigned int nCount); // retail 821D2FB8 (reserves the child list)
extern void sub_821D2E98(sStandInChildList* pList, cStandInChildPoiNode* pChild); // retail 821D2E98 (push_back)
extern char Vtbl_8207FB9C[]; // retail 8207FB9C (cStandInChildPoiNode vtable)

// retail 821C9E38: the child nodes are built on the stack (cStandInChildPoiNode constructor inlined), loaded and copied
// into the list.
bool LoadBinaryParentPoiNode(cStandInParentPoiNode* pNode, cAIFileIO* pFile)
{
    if (!LoadBinaryPoiNode(pNode, pFile))
        return false;
    unsigned int nCount = 0;
    pFile->Read(&nCount, 4);
    sub_821D3138(&pNode->m_Children);
    sub_821D2FB8(&pNode->m_Children, nCount);
    for (unsigned int i = 0; i < nCount; ++i)
    {
        char aChild[sizeof(cStandInChildPoiNode)];
        cStandInChildPoiNode* pChild = (cStandInChildPoiNode*)aChild;
        sub_821CA038(pChild, *(unsigned int*)((char*)pNode + 4), *(unsigned int*)((char*)pNode + 8));
        *(char**)pChild = Vtbl_8207FB9C;
        pChild->m_nChildID = 0;
        pChild->m_fNoise = g_fChildNoiseDefault_82BAC840;
        LoadBinaryChildPoiNode(pChild, pFile);
        sub_821D2E98(&pNode->m_Children, pChild);
        typedef std::string tString;
        pChild->m_ScriptName.~tString();
    }
    return g_bXmlLoadOk;
}

// children are saved through vtable slot 3 (byte offset 0xC)
struct sStandInSaveBinaryVirtual
{
    virtual void Unknown00();
    virtual void Unknown04();
    virtual void Unknown08();
    virtual void SaveBinary(cAIFileIO* pFile);
};

// retail 821C9F50
void SaveBinaryParentPoiNode(cStandInParentPoiNode* pNode, cAIFileIO* pFile)
{
    SaveBinaryPoiNode(pNode, pFile);
    pFile->WriteU32(pNode->m_Children.size());
    if (pNode->m_Children.size() != 0)
    {
        for (cStandInChildPoiNode* p = pNode->m_Children.m_pFirst; p != pNode->m_Children.m_pLast; ++p)
            ((sStandInSaveBinaryVirtual*)p)->SaveBinary(pFile);
    }
}