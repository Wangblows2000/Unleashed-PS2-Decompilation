#include "common.h"
// Assignment (TENTATIVE): copies members +4, +0xC and +0x30 from src, then replaces the owned object at
// +0x38 with a fresh CSDLIB_CFontList (allocated through func_0028DEE0()'s virtual slot 3 with file D_007CB570,
// line 0x53) that copies src's object through virtual slot 1.
extern "C" char D_007CB570[];
class UnkVirt_00283CE0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* v3(u32 n, const char* f, s32 l);
};
extern "C" UnkVirt_00283CE0* func_0028DEE0(void);
extern "C" void CsdmRCPtr_Assign(void* d, void* s);
extern "C" void func_002865A0(void* p, s32 n);
extern "C" void func_00286560(void* p, s32 n);
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
extern "C" u8 D_00851F40[];
extern "C" u8 D_00851F30[];
extern "C" u8 D_0084A130[];
class UnkVirt_00283CE0_O {
public:
    virtual ~UnkVirt_00283CE0_O();
    virtual void v1(UnkVirt_00283CE0_O* src);
};
struct T85S_00283CE0 {
    char pad0[4];
    char a4[8];
    s32 xC;
    char pad10[0x20];
    char a30[8];
    UnkVirt_00283CE0_O* p38;
};
extern "C" void func_00283CE0(T85S_00283CE0* self, T85S_00283CE0* src) {
    char* n;
    UnkVirt_00283CE0_O* o;
    CsdmRCPtr_Assign(self->a4, src->a4);
    self->xC = src->xC;
    CsdmRCPtr_Assign(self->a30, src->a30);
    if (self->p38) {
        delete self->p38;
        self->p38 = 0;
    }
    if (src->p38) {
        n = (char*)func_0028DEE0()->v3(0x10, D_007CB570, 0x53);
        if (n) {
            o = src->p38;
            *(u8**)n = D_00851F40;
            char* m = n + 4;
            CSDLIB_RCPtrAbs_Construct(m);
            *(u8**)m = D_0084A130;
            func_002865A0(m, 0);
            func_00286560(m, 0);
            *(s32*)(n + 0xC) = 0;
            *(u8**)n = D_00851F30;
            ((UnkVirt_00283CE0_O*)n)->v1(o);
        }
        self->p38 = (UnkVirt_00283CE0_O*)n;
    }
}
