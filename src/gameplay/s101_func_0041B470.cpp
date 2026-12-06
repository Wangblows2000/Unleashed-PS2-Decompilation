#include "common.h"
struct B72 { u32 d[18]; };
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class UnkVirt_0041B470 { public: char pad[0x1C]; virtual void s0();
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21();
    virtual void s22(); virtual void s23(); virtual void s24(); virtual void s25(); };
extern "C" u8 D_00858700[];
extern "C" u8 D_00858730[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_007C2DD0[];
extern "C" void* GimTrigger_Construct(void*, int);
extern "C" void func_001F9760(void*, void*);
extern "C" void __construct_array(void*, void*, void*, int, int);
extern "C" void CVector_Construct2();
extern "C" void CVector_Destruct();
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, void*);
extern "C" void* GimTriggerPlane_Construct(char* t, B72* src) {
    GimTrigger_Construct(t, (int)src);
    *(void**)(t + 0x1C) = D_00858700;
    *(void**)(t + 0x48) = D_00858730;
    *(B72*)(t + 0x170) = *src;
    *(void**)(t + 0x1CC) = D_0084A2C0;
    func_001F9760(t + 0x1C0, D_007C2DD0);
    __construct_array(t + 0x1D0, (void*)CVector_Construct2, (void*)CVector_Destruct, 0x10, 4);
    ((UnkVirt_0041B470*)t)->s25();
    C_0084A2C0 v = func_001F9D00(t + 0xC0);
    func_001F80F0(t, &v);
    return t;
}
/* GimTriggerPlane_Construct was func_0041B470 (address 0x0041B470); evidence: analysis/naming/names.csv */
