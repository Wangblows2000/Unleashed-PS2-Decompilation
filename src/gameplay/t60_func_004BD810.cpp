#include "common.h"
struct P { void* v0; char pad[0x18]; void* f1C; P* f20; };
extern "C" P* func_000D6BD0(int n);
extern "C" void TObject_Construct(P* p, void* a);
extern "C" void func_000E5580(P* p, int n);
extern "C" u8 D_0085BD30[];
extern "C" void* D_00872710;
extern "C" u16 D_008738F0;
extern "C" P* D_008738EC;
extern "C" P* func_004BD810(void* a, u16 id) {
    P* p;
    if ((p = func_000D6BD0(0x24)) != 0) {
        TObject_Construct(p, a);
        p->f1C = D_0085BD30;
        p->f20 = func_000D6BD0(1);
        p->v0 = D_00872710;
        D_008738F0 = id;
        D_008738EC = p;
        func_000E5580(p, 4);
    }
    return p;
}
