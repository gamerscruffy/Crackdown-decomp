#ifndef CVEHICLECONTROLLER_H
#define CVEHICLECONTROLLER_H

// PROVISIONAL: the object a cVehicle keeps at +0x850 (its script host is at +0x20). Its class is not modelled yet,
// so the retail members are reached by offset: mode +0x8DC, sub-state +0x8E0, target +0x78C, flag +0x7A8.
// retail 82597E98 (no .pdata): switches the mode (0 off, 1/3 idle variants, 2, 4); modes above 4 are only stored.
__declspec(noinline) void SetVehicleControllerMode(void* pController, int nMode);

#endif
