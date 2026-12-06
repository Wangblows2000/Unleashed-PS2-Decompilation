#include "common.h"
struct O {
    u8 u0[0x4B0]; u8 u4B0[0x20]; u8 u4D0[0x594 - 0x4D0]; s32 u594; u8 p1[0xA10 - 0x598]; u8 uA10[0x34]; s32 uA44;
    u8 p2[0x1440 - 0xA48]; s32 u1440; u8 p3[0x15A0 - 0x1444]; u8 u15A0[0x18]; s32 u15B8;
};
extern "C" void func_0029BBF0(void*);
extern "C" void func_0029BC40(void*);
extern "C" void func_000D9530(void*);
extern "C" void func_000D99E0(void*, s32, s32, s32, s32, s32);
extern "C" void func_000D9880(void*, s32, s32, s32, s32);
extern "C" void BossDarkGaiaThonic_vfunc05_KEEPER(O* s) {
    if (s->u594 != 0 && s->uA44 != 0) {
        func_0029BBF0(s->uA10);
        func_000D9530(s->u4B0);
        func_000D99E0(s->u4D0, s->u594, s->u594, 0x80000000, 0, 1);
        func_0029BC40(s->uA10);
        if (s->u1440 != 0 && s->u15B8 != 0) {
            func_000D9530(s->u15A0);
            func_000D9880(s->u4D0, s->u1440, 0x80000000, 0, 1);
        }
    }
}
