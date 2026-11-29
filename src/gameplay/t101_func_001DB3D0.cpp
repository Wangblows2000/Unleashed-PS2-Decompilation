#include "common.h"
extern "C" void* D_008710A4;
extern "C" u32 func_0016DF70(void*, s32);
extern "C" s32 func_001E24D0(void*);
extern "C" s32 func_001856C0(void*, s32);
extern "C" void func_001DFEF0(void*);
extern "C" s32 func_001DB570(void*);
extern "C" void func_001DB630(void*);
extern "C" s32 func_001E8070(void*);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" s32 func_001DB3D0(void* self, s32 unused, s32 flag) {
    u8 a = func_0016DF70(self, 0x10);
    u8 b = func_0016DF70(self, 0x8000);
    if (flag) b = 0;
    if (func_001E24D0(self)) return 0;
    if (!func_001856C0(self, 0x19)) {
        if (!flag && func_001856C0(self, 0x1A)) {
            func_001DFEF0(self);
            if (a && b) {
                if (func_001DB570(self)) { func_001DB630(self); return 1; }
            } else if (b) {
                if (func_001E8070(self)) {
                    u8 t1[0x10];
                    func_000DCC90(t1, D_008710A4);
                    func_0016E760(self, t1);
                    func_000D2760(t1, -1);
                    return 1;
                } else {
                    u8 t2[0x10];
                    func_000DCC90(t2, D_008710A4);
                    func_0016E760(self, t2);
                    func_000D2760(t2, -1);
                    return 1;
                }
            } else if (a && func_001DB570(self)) { func_001DB630(self); return 1; }
        } else if (a && func_001DB570(self)) { func_001DB630(self); return 1; }
    }
    return 0;
}
