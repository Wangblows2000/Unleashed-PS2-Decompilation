#include "common.h"
class CB { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void add_ref_copy() { ++use; }
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } } };
struct SP { void* px; CB* pn; SP(const SP&); ~SP() { if (pn) pn->release(); } };
struct SPM { void* px; CB* pn;
    void operator=(const SP& r) {
        px = r.px;
        CB* tmp = r.pn;
        if (tmp != pn) {
            if (tmp) tmp->add_ref_copy();
            if (pn) pn->release();
            pn = tmp;
        }
    } };
struct Str { u32 w0; u32 w4; const char* p8; const char* c() const { return (w0 & 1) ? p8 : (const char*)this + 1; } };
class CO_002392E0_00239300 { public: char b[8]; CO_002392E0_00239300(void* a); ~CO_002392E0_00239300(); };
struct S { char pad[0x1C]; void* vt1C; char pad2[0x48 - 0x20]; void* vt48; char pad3[0x110 - 0x4C];
    u8 b110; char p3[3]; SPM a; void* x11C; SPM b; s32 x128; s32 x12C; f32 f130; s32 x134; u8 b138; u8 b139; };
extern "C" char D_00877120[];
extern "C" char* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char D_00880D50[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p);
extern "C" void* __register_global_object(void* o, void* d, void* n);
extern "C" void* func_000E5540(void* p, int n);
extern "C" void CPathObject_Construct(S* s, void* p);
extern "C" char D_00850850[], D_00850880[];
extern "C" SP func_00239350(CO_002392E0_00239300* l, const char* s);
extern "C" void* func_002375B0(void* p, void* a);
extern "C" SP func_00237630(void* p, void* a);
extern "C" S* CObjForwardPath_Construct(S* s, void* a1, Str* a2, void* a3, s32 t0, u8 t1, u8 t2, f32 f) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00880D50);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    CPathObject_Construct(s, func_000E5540(D_00872CD8, 0xB));
    s->vt1C = D_00850850;
    s->vt48 = D_00850880;
    s->b110 = 0;
    s->a.px = 0; s->a.pn = 0;
    s->b.px = 0; s->b.pn = 0;
    s->x128 = 0; s->x12C = 0;
    s->f130 = f; s->x134 = t0; s->b138 = t1; s->b139 = t2;
    CO_002392E0_00239300 l(a1);
    s->a = func_00239350(&l, a2->c());
    s->x11C = func_002375B0(s->a.px, a3);
    s->b = func_00237630(s->a.px, s->x11C);
    return s;
}
/* CObjForwardPath_Construct was func_0022EA60 (address 0x0022EA60); evidence: analysis/naming/names.csv */
