#include "common.h"
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_008988C0[];
extern "C" int D_008727DC;
extern "C" void* D_00873998;
extern "C" int D_0087399C;
extern "C" char* D_00872CE8;
extern "C" u8 D_0085D110[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void func_000E4CE0(void* p);
extern "C" void func_00539F80(void* o, void (*d)(void*), void* c);
extern "C" int func_000E5540(void* m, int k);
extern "C" void TObject_Construct(void* p, int v);
extern "C" void func_000D2930(void* p);
extern "C" void func_000DA100(void* p);
extern "C" void func_004E3DD0(void* p);
extern "C" void func_004E3D70(void* p);
extern "C" void __construct_array(void* p, void (*c)(void*), void (*d)(void*), int sz, int n);
extern "C" void* func_000FDA10(void* p, int k);
extern "C" void func_000FE1A0(void* d, void* s);
extern "C" void func_000FD0C0(void* p, int f);
extern "C" void func_000DA1A0(void* p, int f);
extern "C" void func_000DA330(void* p, int a, int b, int c);
extern "C" void func_000DAC00(void* p);
struct Q { char pad[0x14]; int f14; };
struct R {
    char pad[0x18];
    u32 f18;
    char pad2[0xC];
    R(void* s) { func_000FE1A0(this, s); }
    ~R() { func_000FD0C0(this, -1); }
};
static inline void* mgr1() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, func_000E4CE0, D_008988C0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" char* func_004E3C10(char* self) {
    TObject_Construct(self, func_000E5540(mgr1(), 0xE));
    *(void**)(self + 0x1C) = D_0085D110;
    func_000D2930(self + 0x20);
    func_000DA100(self + 0x4C);
    __construct_array(self + 0x70, func_004E3DD0, func_004E3D70, 0x20, 0x20);
    *(int*)self = D_008727DC;
    D_00873998 = self;
    D_0087399C = 0;
    char* m = D_00872CE8;
    if (m) {
        R r(func_000FDA10(m + 0xCC, 0xE));
        if (r.f18 < 0x20) return self;
        func_000DA1A0(self + 0x4C, 1);
        func_000DA330(self + 0x4C, 0, ((Q*)func_000FDA10(&r, 0))->f14, 0);
        func_000DAC00(self + 0x4C);
    }
    return self;
}
