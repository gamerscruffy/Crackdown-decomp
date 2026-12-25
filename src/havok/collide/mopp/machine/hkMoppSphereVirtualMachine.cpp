// .\collide\mopp\machine\hkMoppSphereVirtualMachine.cpp
// Havok 4.x MOPP sphere query interpreter (raw-offset style).
// Machine ("this", pVm) layout used here: +0x10/+0x14/+0x18 = sphere centre (int), +0x1C = sphere radius (int).
// Query state (0x28 bytes copied on change, rest is scratch): [0..2] centre relative to the current cell,
// [3] radius, [4..6] cell origin, [7] primitive offset, [8] shift, [9..12] properties.
extern void sub_8294EF80(void* pStream, char* pBuffer, int nSize, bool bFlag); // retail 8294EF80 (hkOstream over a buffer)
extern void sub_8294ED58(void* pStream, const char* pText);                    // retail 8294ED58 (stream write)
extern void sub_8294F000(void* pStream);                                       // retail 8294F000 (hkOstream destructor)
extern char sub_829801E8(int nFlags);                                          // retail 829801E8
extern void sub_829A8BC0(void* pThis, int nId, void* pProps);               // retail 829A8BC0 (PushBackIndirect; 3 args at call site)
extern void** g_pUnknown82D1AF94;                                              // retail 82D1AF94: the Havok error handler
extern "C" void* memcpy(void*, const void*, unsigned);

static char s_bErrorReady_82D1C0C0; // retail 82D1C0C0

#define MS_U16(p) (((p)[1] << 8) + (p)[2])

// retail 829A8C30 - PROVISIONAL name for the sphere-query interpreter; walks the MOPP byte code, recursing on the
// "near" branch of split commands and iterating on the other branch
void hkMoppSphereVirtualMachine_Query_829A8C30(char* pThis, int* pState, const unsigned char* pCode)
{
    int local[16]; // retail frame copy of the query state (0x28 bytes copied)

    if (!s_bErrorReady_82D1C0C0)
    {
        s_bErrorReady_82D1C0C0 = sub_829801E8(4);
        if (!s_bErrorReady_82D1C0C0)
            return;
    }

    for (;;)
    {
        unsigned op = pCode[0];
        int nA, nB, nVal, nRadius;

        if (op > 0x6B)
            goto unknown;

        switch (op)
        {
        case 0x00:
            return;

        case 0x01: case 0x02: case 0x03: case 0x04:
        {
            // rescale the query state into the frame copy (shift decreases by the opcode)
            int nShift = pState[8] - (int)op;
            int nX = (pState[4] + pCode[1]) << op;
            int nY = (pState[5] + pCode[2]) << op;
            int nZ = (pState[6] + pCode[3]) << op;
            local[8] = nShift;
            local[4] = nX;
            local[0] = (*(int*)(pThis + 0x10) >> nShift) - nX;
            local[5] = nY;
            local[1] = (*(int*)(pThis + 0x14) >> nShift) - nY;
            local[6] = nZ;
            local[2] = (*(int*)(pThis + 0x18) >> nShift) - nZ;
            local[3] = (*(int*)(pThis + 0x1C) >> nShift) + 1;
            local[7] = pState[7];
            local[9] = pState[9];
            pState = local;
            pCode += 4;
            continue;
        }

        case 0x05:
            pCode += pCode[1] + 2;
            continue;
        case 0x06:
            pCode += MS_U16(pCode) + 3;
            continue;
        case 0x07:
            pCode += ((MS_U16(pCode) << 8) + pCode[3]) + 4;
            continue;

        case 0x09:
            if (pState != local) { memcpy(local, pState, 0x28); pState = local; }
            local[7] += pCode[1];
            pCode += 2;
            continue;
        case 0x0A:
            if (pState != local) { memcpy(local, pState, 0x28); pState = local; }
            local[7] += MS_U16(pCode);
            pCode += 3;
            continue;
        case 0x0B:
            if (pState != local) { memcpy(local, pState, 0x28); pState = local; }
            local[7] = (((MS_U16(pCode) << 8) + pCode[3]) << 8) + pCode[4];
            pCode += 5;
            continue;

        case 0x10: case 0x11: case 0x12:
            nA = pState[op - 0x10] ; // axis
            nB = pCode[1];
            nVal = pCode[2];
            nRadius = pState[3];
            goto splitCheck;

        case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
        {
            int s0 = pState[0], s1 = pState[1], s2 = pState[2];
            switch (op)
            {
            case 0x13: nA = s2 + s1; break;
            case 0x14: nA = (s1 - s2) + 0xFF; break;
            case 0x15: nA = s2 + s0; break;
            case 0x16: nA = (s0 - s2) + 0xFF; break;
            case 0x17: nA = s1 + s0; break;
            default:   nA = (s0 - s1) + 0xFF; break;
            }
            nB = pCode[1] << 1;
            nVal = pCode[2] << 1;
            nRadius = (pState[3] >> 1) + pState[3] + 1;
            goto splitCheck;
        }

        case 0x19: case 0x1A: case 0x1B: case 0x1C:
        {
            int s0 = pState[0], s1 = pState[1], s2 = pState[2];
            switch (op)
            {
            case 0x19: nA = s2 + s1 + s0; break;
            case 0x1A: nA = (s1 - s2) + s0 + 0xFF; break;
            case 0x1B: nA = (s2 - s1) + s0 + 0xFF; break;
            default:   nA = ((s0 - s2) - s1) + 0x1FE; break;
            }
            nB = pCode[1] * 3;
            nVal = pCode[2] * 3;
            nRadius = pState[3] << 2;
            goto splitCheck;
        }

        case 0x20: case 0x21: case 0x22:
        {
            const unsigned char* pNear = pCode + 3;
            nA = pState[op - 0x20];
            pCode = pNear;
            if (pState[3] + nA < (int)pNear[-2])
                continue;
            pCode = pNear + pNear[-1];
            if ((int)(pState[3] + pNear[-2] + 1) < nA)
                continue;
            hkMoppSphereVirtualMachine_Query_829A8C30(pThis, pState, pNear);
            continue;
        }

        case 0x23: case 0x24: case 0x25:
        {
            const unsigned char* pNext = pCode + 7;
            int nOff1 = (pCode[3] << 8) + pCode[4];
            int nOff2 = (pCode[5] << 8) + pCode[6];
            nA = pState[op - 0x23];
            if (pState[3] + nA < (int)pCode[2])
            {
                pCode = pNext + nOff1;
                continue;
            }
            pCode = pNext + nOff2;
            if (pState[3] + (int)pNext[-6] < nA)
                continue;
            hkMoppSphereVirtualMachine_Query_829A8C30(pThis, pState, pNext + nOff1);
            continue;
        }

        case 0x26: case 0x27: case 0x28:
            nA = pState[op - 0x26];
            if (pState[3] + nA < (int)pCode[1] || (int)(pCode[2] + pState[3]) < nA)
                return;
            pCode += 3;
            continue;

        case 0x29: case 0x2A: case 0x2B:
        {
            // uses the machine's own centre/radius instead of the state
            int nCentre = *(int*)(pThis + 0x10 + (op - 0x29) * 4);
            int nR = *(int*)(pThis + 0x1C);
            if (nR + nCentre < (int)((pCode[1] << 16) + (pCode[2] << 8) + pCode[3]) ||
                (int)((pCode[4] << 16) + (pCode[5] << 8) + pCode[6]) + nR < nCentre)
                return;
            pCode += 7;
            continue;
        }

        case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x3E: case 0x3F:
        case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47:
        case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F:
            nVal = (int)(op - 0x30);
            break;
        case 0x50:
            nVal = pCode[1];
            break;
        case 0x51:
            nVal = MS_U16(pCode);
            break;
        case 0x52:
            nVal = (MS_U16(pCode) << 8) + pCode[3];
            break;
        case 0x53:
            nVal = (((MS_U16(pCode) << 8) + pCode[3]) << 8) + pCode[4];
            break;

        case 0x60: case 0x61: case 0x62: case 0x63:
            if (pState != local) { int n = pState[9]; memcpy(local, pState, 0x28); pState = local; local[9] = n; }
            local[9 + (op - 0x60)] = pCode[1];
            pCode += 2;
            continue;
        case 0x64: case 0x65: case 0x66: case 0x67:
            if (pState != local) { int n = pState[9]; memcpy(local, pState, 0x28); pState = local; local[9] = n; }
            local[9 + (op - 0x64)] = MS_U16(pCode);
            pCode += 3;
            continue;
        case 0x68: case 0x69: case 0x6A: case 0x6B:
            if (pState != local) { int n = pState[9]; memcpy(local, pState, 0x28); pState = local; local[9] = n; }
            local[9 + (op - 0x68)] = (((MS_U16(pCode) << 8) + pCode[3]) << 8) + pCode[4];
            pCode += 5;
            continue;

        default:
            goto unknown;
        }

        // output commands: push primitive id (offset + value) with the properties
        sub_829A8BC0(pThis, pState[7] + nVal, &pState[9]);
        return;

    splitCheck:
        // generic 4-byte split: [op][min][max][skip]
        {
            const unsigned char* pNear = pCode + 4;
            unsigned nSkip = pCode[3];
            pCode = pNear;
            if (nRadius + nA < nVal)
                continue;
            pCode = pNear + nSkip;
            if (nRadius + nB < nA)
                continue;
            hkMoppSphereVirtualMachine_Query_829A8C30(pThis, pState, pNear);
            continue;
        }

    unknown:
        {
            char szBuffer[0x200];
            char stream[0x18];
            sub_8294EF80(stream, szBuffer, 0x200, true);
            sub_8294ED58(stream, "Unknown command.\n");
            ((void (*)(void*, int, int, const char*, const char*, int))(*(void***)g_pUnknown82D1AF94)[2])(
                g_pUnknown82D1AF94, 3, 0x1298FEDD, szBuffer, ".\\collide\\mopp\\machine\\hkMoppSphereVirtualMachine.cpp", 0x124);
            sub_8294F000(stream);
        }
        continue;
    }
}
