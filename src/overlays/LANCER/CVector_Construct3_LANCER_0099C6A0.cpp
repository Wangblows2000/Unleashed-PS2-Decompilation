#include "common.h"
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_001F94C0(void*);
extern "C" void* func_000D6BD0(s32);
extern "C" void* func_001ECFA0(void*);
extern "C" void* func_00201E80(void*, void*);
extern u8 D_007C2DE0[];
extern void* D_00872F48;
extern u8 D_0086DC28[];
struct S { s32 w0; u8 p[0xC]; u8 q10[0x40]; s32 f50,f54,f58,f5C,f60,f64,f68,f6C,f70,f74; u8 p2[0x80-0x78]; u8 m80[0xC]; void* vp8C; s32 f90,f94; void* f98; };
extern "C" S* CVector_Construct3_LANCER(S* s) {
    s->w0 = 0;
    func_001FA490(s->q10, D_007C2DE0);
    s->f50=0; s->f54=0; s->f58=0; s->f5C=0; s->f60=0; s->f64=0; s->f68=0; s->f6C=0; s->f70=0; s->f74=0;
    s->vp8C = D_0086DC28;
    func_001F94C0(s->m80);
    s->f90 = 0; s->f94 = 0;
    void* p = func_000D6BD0(4);
    if (p != 0) p = func_00201E80(p, func_001ECFA0(D_00872F48));
    s->f98 = p;
    return s;
}
