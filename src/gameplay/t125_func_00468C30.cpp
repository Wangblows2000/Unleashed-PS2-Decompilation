#include "common.h"
extern "C" char D_007FCBA0[];
extern "C" char D_007FCBA8[];
extern "C" char D_007FCBB0[];
extern "C" char D_007FCC88[];
extern "C" char D_007FCC90[];
extern "C" char D_007FCCA0[];
extern "C" char D_007FCCB0[];
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; void rel() { CSDLIB_RCPtrAbs_Construct2(this, 0); } };
struct CD_000D2760 {
    u32 w0;
    u32 w4;
    char* p8;
    CD_000D2760(const CD_000D2760& o);
    ~CD_000D2760();
    const char* c_str() const { return (w0 & 1) ? p8 : (const char*)this + 1; }
};
struct Obj { char pad[0xC]; void* pC; char pad2[0x24C - 0x10]; char m24C[4]; };
extern "C" void HeapStack_Push(s32 a);
extern "C" void HeapStack_Pop();
extern "C" void LoadNcpFilesFromArchive(void* p, void* a);
extern "C" CD_000D2760 func_00468130(Obj* p);
extern "C" void* func_00222FE0(void* p, const char* s);
extern "C" void func_00216E00(void* p, void* a);
extern "C" void func_00216F00(void* p);
extern "C" void func_00217140(void* p);
extern "C" void func_00217220(void* p);
extern "C" void func_0046B3D0(Obj* p);
extern "C" s32 func_0046DA20(Obj* p);
extern "C" s32 func_00681230(char* d, const char* f, ...);
extern "C" void func_00217920(void* p, const char* s);
extern "C" void* func_00364F90();
extern "C" s32 func_00367270(void* p, s32 n);
static inline void set(Obj* self, const char* k, const char* v) {
    func_00217920(self->m24C, k);
    CSDLIB_RCPtr_CSDLIB_CScene c(self->m24C, k, v);
    CSDLIB_RCPtrAbs_Construct2(&c, 0);
}
static inline void setFmt(Obj* self, const char* k) {
    char buf[32];
    if (!(u8)func_0046DA20(self)) func_00681230(buf, D_007FCBA0, D_007FCBA8);
    else func_00681230(buf, D_007FCBB0, D_007FCBA8);
    set(self, k, buf);
}
extern "C" void func_00468C30(Obj* self, void* a) {
    HeapStack_Push(6);
    LoadNcpFilesFromArchive(self->pC, a);
    HeapStack_Pop();
    CD_000D2760 s = func_00468130(self);
    func_00216E00(self->m24C, func_00222FE0(self->pC, s.c_str()));
    func_00216F00(self->m24C);
    func_00217140(self->m24C);
    func_00217220(self->m24C);
    func_0046B3D0(self);
    setFmt(self, D_007FCC88);
    set(self, D_007FCC90, D_007FCBA8);
    if (func_00367270(func_00364F90(), 0)) {
        setFmt(self, D_007FCCA0);
        setFmt(self, D_007FCCB0);
    }
}
