#include "common.h"
extern "C" u8 D_00851EB0[];
extern "C" u8 D_0084A130[];
extern "C" u8 D_00851EF0[];
extern "C" u8 D_00851EA0[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
extern "C" void func_002865A0(void* p, int v);
extern "C" void func_00286560(void* p, int v);
extern "C" void CsdmRCPtr_Assign(void* t, void* o);
struct E280710 { char pad[0x144]; };
struct R280710 { s32 a; E280710* e; char pad[8]; };
struct B280710 { s32 a; R280710* r; };
struct K280710 { s32 a; s32 i; s32 j; };
struct S280710 { s32 a; char rc[8]; B280710* b; };
struct O280710 { void* vt; char in[8]; E280710* e; char pad[8]; char in2[8]; };
extern "C" O280710* func_00280710(S280710* self, O280710* p, K280710* k) {
    E280710* e = &self->b->r[k->i].e[k->j];
    if (p) {
        char* in = p->in;
        p->vt = D_00851EB0;
        CSDLIB_RCPtrAbs_Construct(in);
        *(void**)in = D_0084A130;
        func_002865A0(in, 0);
        func_00286560(in, 0);
        p->e = 0;
        p->vt = D_00851EF0;
        char* in2 = p->in2;
        CSDLIB_RCPtrAbs_Construct(in2);
        *(void**)in2 = D_00851EA0;
        func_002865A0(in2, 0);
        func_00286560(p->in, 0);
        p->e = 0;
        CsdmRCPtr_Assign(p->in, self->rc);
        p->e = e;
    }
    return p;
}
