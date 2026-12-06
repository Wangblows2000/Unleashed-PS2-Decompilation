#include "common.h"
extern "C" void func_0067ECC8(void* p, s32 v, s32 n);
extern "C" void CAnalysisPadBase_vfunc02(void* p);
class O;
typedef void (O::*PM)();
class O {
public:
    void func_005031D0();
    char pad[0x10C];
    u8 b10C;
    char pad2[0x240 - 0x10D];
    char buf[0x20];
    PM pm;
};
extern "C" void func_00503330(O* o, u32* m) {
    switch (*m) {
    case 0:
        break;
    case 1:
    case 2:
    case 6:
        func_0067ECC8(o->buf, 0, 0x20);
        CAnalysisPadBase_vfunc02(o);
        o->b10C = 1;
        o->pm = &O::func_005031D0;
        break;
    case 3:
    case 4:
    case 5:
    case 7:
        break;
    }
}
