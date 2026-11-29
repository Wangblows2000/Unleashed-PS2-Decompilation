#include "common.h"
struct G { char p0[0x14]; s32 x14; };
extern "C" G D_0087F7B0;
extern "C" char D_007FA980[];
extern "C" char D_007FA990[];
extern "C" char D_007FA9A0[];
extern "C" char D_007FA9B0[];
extern "C" char D_007FA8C8[];
extern "C" int func_00445200(char*);
extern "C" void func_00222FD0(s32);
extern "C" int func_0010D300(G*);
extern "C" int func_0010D340(G*);
extern "C" void func_00443110(char*);
extern "C" void func_00443E50(char*);
extern "C" int func_002173B0(char*, char*);
extern "C" int func_00217440(char*, char*, char*);
extern "C" void func_00216E70(char*);
extern "C" int func_003ADD20(char*);
static inline void Common(char* s) {
    if (!func_0010D340(&D_0087F7B0)) func_00216E70(s + 0x80C);
    if (func_003ADD20(s)) func_00216E70(s + 0x2C0);
    func_00216E70(s + 0x824);
    char* p = *(char**)(s + 0x31C);
    if (p) {
        *(u16*)(p + 4) |= 1;
        *(char**)(s + 0x31C) = 0;
    }
    *(u8*)(s + 0xA43) = 1;
    *(s8*)(s + 0xA7D) = 5;
}
extern "C" void func_004446F0(char* s) {
    if (!func_00445200(s)) {
        if (*(u8*)(s + 0xA7C) == 0) {
            if (--*(s8*)(s + 0xA7D) <= 0) {
                func_00222FD0(*(s32*)(s + 0xC));
                *(u8*)(s + 0xA7C) = 1;
            }
        }
        return;
    }
    if (func_0010D300(&D_0087F7B0)) {
        func_00443110(s);
        return;
    }
    if (func_0010D340(&D_0087F7B0)) {
        func_00443E50(s);
        return;
    }
    if (D_0087F7B0.x14 == 0) {
        if (!func_002173B0(s + 0x80C, D_007FA980)) return;
        if (!func_00217440(s + 0x80C, D_007FA980, D_007FA990)) return;
        if (!func_00445200(s)) return;
        Common(s);
        return;
    }
    if (!func_002173B0(s + 0x80C, D_007FA9A0)) return;
    if (!func_002173B0(s + 0x80C, D_007FA9B0)) return;
    if (!func_00217440(s + 0x80C, D_007FA9A0, D_007FA8C8)) return;
    if (!func_00217440(s + 0x80C, D_007FA9B0, D_007FA8C8)) return;
    if (!func_00445200(s)) return;
    Common(s);
}
