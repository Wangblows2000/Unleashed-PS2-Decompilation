#include "common.h"
extern "C" u8 D_00851F40[];
extern "C" u8 D_00851F30[];
extern "C" u8 D_0084A130[];
extern "C" char D_007CB570[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
extern "C" void func_002865A0(void* p, int v);
extern "C" void func_00286560(void* p, int v);
class UnkVirt_00285230 { public: virtual ~UnkVirt_00285230(); virtual void v1(void* d); };
class Alloc285230 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void* alloc(s32 n, const char* f, s32 line); };
extern "C" Alloc285230* func_0028DEE0();
struct C285230 { void* vt; char m[8]; int c; };
struct N285230 { char pad[0x10]; char rc[8]; };
struct It285230 { N285230* p; It285230(N285230* q) : p(q) {} };
extern "C" void func_000FEA60(It285230* it);
extern "C" void* func_002864C0(void* p);
extern "C" void func_002882D0(void* p, void* d);
struct S285230 { char pad[0x14]; char head[8]; N285230* first; char pad20[0x18]; UnkVirt_00285230* ctl; };
extern "C" void func_00285230(S285230* self, void* d) {
    if (self->ctl) {
        delete self->ctl;
        self->ctl = 0;
    }
    if (d) {
        C285230* p = (C285230*)func_0028DEE0()->alloc(0x10, D_007CB570, 0x54F);
        if (p) {
            char* in = p->m;
            p->vt = D_00851F40;
            CSDLIB_RCPtrAbs_Construct(in);
            *(void**)in = D_0084A130;
            func_002865A0(in, 0);
            func_00286560(in, 0);
            p->c = 0;
            p->vt = D_00851F30;
            ((UnkVirt_00285230*)p)->v1(d);
        }
        self->ctl = (UnkVirt_00285230*)p;
    }
    for (It285230 it(self->first); it.p != (N285230*)self->head; func_000FEA60(&it)) {
        func_002882D0(func_002864C0(it.p->rc), d);
    }
}
