// Analog bawaan game -> gerak gaya WASD (8 arah, langsung penuh)
// Plugin AML untuk GTA SA Android. Compile bersama AML SDK (mod/amlmod.h).
#include <mod/amlmod.h>
#include <stdint.h>
#include <stdlib.h>

MYMOD(net.sugushytam.wasdanalog, WASD Analog, 1.0, SugusHytam)

static const int DEADZONE = 32;   // geseran minimum (0-127)
static const int FULL     = 127;  // kekuatan gerak penuh

// axis = sumbu yang diminta, other = sumbu satunya
static int16_t Snap(int axis, int other)
{
    int a = abs(axis), o = abs(other);
    if (a < DEADZONE) return 0;
    if (a * 100 < o * 41) return 0;   // di luar sektor serong (22,5 derajat)
    return axis > 0 ? FULL : -FULL;
}

DECL_HOOK(int16_t, WalkLR, void* pad);
DECL_HOOK(int16_t, WalkUD, void* pad);

int16_t HookOf_WalkLR(void* pad)
{
    return Snap(WalkLR(pad), WalkUD(pad));
}

int16_t HookOf_WalkUD(void* pad)
{
    return Snap(WalkUD(pad), WalkLR(pad));
}

extern "C" void OnModLoad()
{
    void* hGTASA = aml->GetLibHandle("libGTASA.so");
    if (!hGTASA) return;

    uintptr_t lr = aml->GetSym(hGTASA, "_ZN4CPad19GetPedWalkLeftRightEv");
    uintptr_t ud = aml->GetSym(hGTASA, "_ZN4CPad16GetPedWalkUpDownEv");
    if (!lr || !ud) return;

    HOOK(WalkLR, lr);
    HOOK(WalkUD, ud);
}
