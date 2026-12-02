// Per-state link helpers of the prop state hosts (PROVISIONAL grouping; names made up from behaviour).
// Pattern: a virtual (slot at the given vtable offset) returns the state object for one state; the host keeps a
// link to its current state object (sub_8237DAB8 swaps it, detaching the old target and attaching the new one).
// Retail instantiates these once per state per class, hence the many near-identical functions.
struct sStateHost210 { void** vtbl; char pad[0x840 - 4]; void* pStateLink; }; // link at +0x840
struct sStateHost120 { void** vtbl; char pad[0x480 - 4]; void* pStateLink; char pad2[0x4b4 - 0x484]; float fField4B4; }; // link at +0x480
extern const float g_afStateHostConsts[]; // retail 82C3E11C table (PROVISIONAL); [4] used here

extern int sub_8237DAB8(void* pLink, void* pNewTarget); // retail 8237DAB8 (observer link swap)

#define STATE_SLOT(self, off) (((void* (*)(void*))((self)->vtbl[(off) / 4]))(self))

bool PropStateIs_538_82353540(sStateHost120* self) // retail 82353540
{
    return self->pStateLink == STATE_SLOT(self, 0x538);
}

void PropStateSet_46c_82363A18(sStateHost120* self) // retail 82363A18
{
    sub_8237DAB8(&self->pStateLink, STATE_SLOT(self, 0x46c));
}

void PropStateSet_46c_82369218(sStateHost120* self) // retail 82369218
{
    self->fField4B4 = g_afStateHostConsts[4];
    sub_8237DAB8(&self->pStateLink, STATE_SLOT(self, 0x46c));
}

void PropStateSet_488_825202B8(sStateHost210* self) // retail 825202B8
{
    sub_8237DAB8(&self->pStateLink, STATE_SLOT(self, 0x488));
}

void PropStateSet_48c_82520300(sStateHost210* self) // retail 82520300
{
    sub_8237DAB8(&self->pStateLink, STATE_SLOT(self, 0x48c));
}

void PropStateSet_498_82520348(sStateHost210* self) // retail 82520348
{
    sub_8237DAB8(&self->pStateLink, STATE_SLOT(self, 0x498));
}

bool PropStateIs_48c_82520390(sStateHost210* self) // retail 82520390
{
    return self->pStateLink == STATE_SLOT(self, 0x48c);
}

bool PropStateIs_494_825203E0(sStateHost210* self) // retail 825203E0
{
    return self->pStateLink == STATE_SLOT(self, 0x494);
}

void PropStateSet_494_825233B8(sStateHost210* self) // retail 825233B8
{
    sub_8237DAB8(&self->pStateLink, STATE_SLOT(self, 0x494));
}

void PropStateSet_49c_82523400(sStateHost210* self) // retail 82523400
{
    sub_8237DAB8(&self->pStateLink, STATE_SLOT(self, 0x49c));
}

void PropStateSet_4a0_82523448(sStateHost210* self) // retail 82523448
{
    sub_8237DAB8(&self->pStateLink, STATE_SLOT(self, 0x4a0));
}

void PropStateSet_4a4_82523490(sStateHost210* self) // retail 82523490
{
    sub_8237DAB8(&self->pStateLink, STATE_SLOT(self, 0x4a4));
}

void PropStateSet_4a8_825234D8(sStateHost210* self) // retail 825234D8
{
    sub_8237DAB8(&self->pStateLink, STATE_SLOT(self, 0x4a8));
}

bool PropStateIs_4a0_82523520(sStateHost210* self) // retail 82523520
{
    return self->pStateLink == STATE_SLOT(self, 0x4a0);
}

bool PropStateIs_4a4_82523570(sStateHost210* self) // retail 82523570
{
    return self->pStateLink == STATE_SLOT(self, 0x4a4);
}

bool PropStateIs_4a8_825235C0(sStateHost210* self) // retail 825235C0
{
    return self->pStateLink == STATE_SLOT(self, 0x4a8);
}

void PropStateSet_490_825266B0(sStateHost210* self) // retail 825266B0
{
    sub_8237DAB8(&self->pStateLink, STATE_SLOT(self, 0x490));
}

bool PropStateIs_490_825266F8(sStateHost210* self) // retail 825266F8
{
    return self->pStateLink == STATE_SLOT(self, 0x490);
}

bool PropStateIs_49c_82526748(sStateHost210* self) // retail 82526748
{
    return self->pStateLink == STATE_SLOT(self, 0x49c);
}

bool PropStateIs_488_82528F50(sStateHost210* self) // retail 82528F50
{
    return self->pStateLink == STATE_SLOT(self, 0x488);
}

void PropStateSet_4d4_825295A8(sStateHost210* self) // retail 825295A8
{
    sub_8237DAB8(&self->pStateLink, STATE_SLOT(self, 0x4d4));
}

bool PropStateIs_4d4_825295F0(sStateHost210* self) // retail 825295F0
{
    return self->pStateLink == STATE_SLOT(self, 0x4d4);
}

bool PropStateIs_498_8252A528(sStateHost210* self) // retail 8252A528
{
    return self->pStateLink == STATE_SLOT(self, 0x498);
}
