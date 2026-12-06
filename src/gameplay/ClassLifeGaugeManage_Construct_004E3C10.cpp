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
extern "C" void TMainTask_Destruct(void* p);
extern "C" void func_00539F80(void* o, void (*d)(void*), void* c);
extern "C" int func_000E5540(void* m, int k);
extern "C" void TObject_Construct(void* p, int v);
extern "C" void DisplayerBase_Construct2(void* p);
extern "C" void NNTexList_Construct(void* p);
extern "C" void CVector_Construct92(void* p);
extern "C" void CVector_Destruct92(void* p);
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
            func_00539F80(D_00877120, TMainTask_Destruct, D_008988C0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" char* ClassLifeGaugeManage_Construct(char* self) {
    TObject_Construct(self, func_000E5540(mgr1(), 0xE));
    *(void**)(self + 0x1C) = D_0085D110;
    DisplayerBase_Construct2(self + 0x20);
    NNTexList_Construct(self + 0x4C);
    __construct_array(self + 0x70, CVector_Construct92, CVector_Destruct92, 0x20, 0x20);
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
/* ClassLifeGaugeManage_Construct was func_004E3C10 (address 0x004E3C10); evidence: analysis/naming/names.csv */
