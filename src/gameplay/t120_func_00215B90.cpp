#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
inline void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_00216020 { public: char pad[0x14]; CC_00216020(); };
class CC_00222DC0 { public: char pad[0x10]; CC_00222DC0(); };
class CC_000EA2A0 { public: char pad[0x10]; CC_000EA2A0(); };
class CC_003B3F00 { public: char pad[0x54]; CC_003B3F00(void* p); };
struct CO_000E9C70_000E9A10 { char pad[0x18]; CO_000E9C70_000E9A10(); ~CO_000E9C70_000E9A10(); };
struct CD_000E8710 { char pad[8]; ~CD_000E8710(); };
struct S21 { char pad[0x38]; s32 m38; char pad2[4]; s32 m40; char pad3[0xC]; char* m50; };
extern "C" u8 D_0087C320[];
extern "C" char D_007A6CD8[];
extern "C" {
void* func_000E6890(void* p);
void func_000E6880(void* p, void* q);
void func_000E5AD0(S21* s);
void func_000D8FB0(S21* s);
void* func_000E5A40();
void func_000E1750(void* p);
void func_000E1BB0(void* p, s32 n);
void func_000E1FE0(s32 n);
void func_004CA960();
void func_00215B80(s32 n);
void func_000D61D0(s32 n);
void* func_000DECC0();
void func_0029DFE0(void* p, const char* s);
void func_000D9180(S21* s);
void* func_000E59B0();
void DisplayerListArray_Create(void* p);
s32 func_000FC820();
void* func_000E5920();
void func_000E5300(void* p);
void func_000E52F0(void* p, s32 n);
void func_00215F20(void* p, void* q);
void func_00215E00(void* p, void* q);
void func_000EA170(void* p, void* q);
CD_000E8710 func_000E9BA0(void* p);
void* func_000E9C00(const CO_000E9C70_000E9A10& t, void* p);
void* func_000E9A80(void* p, const CD_000E8710& t);
void* func_000E77B0();
void func_001ED930(void* p, void* q);
void* func_00364F90();
void func_00365180(void* p);
void func_0036F790(void* p, s32 n);
void func_003651B0(void* p, s32 a, s32 b);
void func_002167B0(S21* s);
}
extern "C" void MTitle_vfunc00(S21* s) {
    func_000E6880(D_0087C320, func_000E6890(D_0087C320));
    func_000E5AD0(s);
    func_000D8FB0(s);
    func_000E1750(func_000E5A40());
    func_000E1BB0(func_000E5A40(), 0);
    func_000E1FE0(2);
    func_004CA960();
    func_00215B80(0);
    func_000D61D0(1);
    func_0029DFE0(func_000DECC0(), D_007A6CD8);
    func_000D9180(s);
    s->m40 = 0;
    DisplayerListArray_Create(func_000E59B0());
    s->m38 = func_000FC820();
    func_000E5300(func_000E5920());
    func_000E52F0(func_000E5920(), 2);
    s->m50 = (char*)new CC_00216020;
    func_00215F20(s->m50 + 8, new CC_00222DC0);
    func_00215E00(s->m50, new CC_000EA2A0);
    func_000EA170(s->m50 + 0x10, 0);
    CC_003B3F00* n = new CC_003B3F00(func_000E9A80(func_000E9C00(CO_000E9C70_000E9A10(), s->m50), func_000E9BA0(s->m50 + 8)));
    func_000EA170(s->m50 + 0x10, n);
    func_001ED930(func_000E77B0(), n);
    func_00365180(func_00364F90());
    func_0036F790(func_00364F90(), 1);
    func_003651B0(func_00364F90(), 0, 2);
    func_002167B0(s);
}
/* MTitle_vfunc00 was func_00215B90 (address 0x00215B90); evidence: analysis/naming/names.csv */
