#include "common.h"
extern "C" u8 D_0085A4C0[];
extern "C" void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void* p, int f);
extern "C" void func_000D2760(void* p, int f);
extern "C" void func_00222E30(void* p, int f);
extern "C" void func_0043C690(void* p, int f);
extern "C" void func_0042C080(void* p, int f);
extern "C" void func_00406F40(void* p, int f);
extern "C" void CVector_Destruct83(void* p, int f);
extern "C" void func_0043A480(void* p, int f);
extern "C" void DisplayerBase_Destruct(void* p, int f);
extern "C" void func_000E2C20(void* p, int f);
extern "C" void TObject_Destruct(void* p, int f);
extern "C" void func_005396D0(void* p, void (*d)(), int sz, int n);
extern "C" void CVector_Destruct();
extern "C" void func_000D6BF0(void* p);
static inline void Dt514(char* p) {
    if (p) {
        func_000D2760(p + 0x7C, -1);
        func_000D2760(p + 0x70, -1);
        func_000D2760(p + 0x64, -1);
        func_005396D0(p + 0x40, (void (*)())func_000D2760, 0xC, 3);
        func_000D2760(p + 0x28, -1);
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(p + 0x10, -1);
        func_00222E30(p, -1);
    }
}
extern "C" char* TTalkQTE_Destruct(char* self, s16 flags) {
    if (self) {
        *(void**)(self + 0x1C) = D_0085A4C0;
        char* m = *(char**)(self + 0x198);
        if (m) *(u16*)(m + 4) |= 1;
        *(int*)(self + 0x198) = 0;
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(self + 0x5EC, -1);
        func_000D2760(self + 0x5E0, -1);
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(self + 0x5C8, -1);
        Dt514(self + 0x514);
        func_0043C690(self + 0x4C0, -1);
        func_0042C080(self + 0x4A0, -1);
        func_005396D0(self + 0x470, CVector_Destruct, 0x10, 3);
        func_005396D0(self + 0x444, (void (*)())func_000D2760, 0xC, 3);
        func_000D2760(self + 0x428, -1);
        func_00406F40(self + 0x400, -1);
        CVector_Destruct83(self + 0x220, -1);
        func_000D2760(self + 0x20C, -1);
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(self + 0x1F4, -1);
        func_000D2760(self + 0x1E8, -1);
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(self + 0x1D0, -1);
        func_0043A480(self + 0x1B0, -1);
        DisplayerBase_Destruct(self + 0x154, -1);
        func_00222E30(self + 0x144, -1);
        func_000E2C20(self + 0x20, -1);
        TObject_Destruct(self, 0);
        if (flags > 0) func_000D6BF0(self);
    }
    return self;
}
/* TTalkQTE_Destruct was func_00478900 (address 0x00478900); evidence: analysis/naming/names.csv */
