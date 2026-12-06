#include "common.h"
struct P { void* v0; char pad[0x18]; void* f1C; P* f20; };
extern "C" P* func_000D6BD0(int n);
extern "C" void TObject_Construct(P* p, void* a);
extern "C" void func_000E5580(P* p, int n);
extern "C" u8 D_0085BD70[];
extern "C" void* D_00872714;
extern "C" u16 D_00873904;
extern "C" P* D_008738FC;
extern "C" u16 D_00873900;
extern "C" P* func_004BDBA0(void* a, u16 id) {
    P* p;
    if ((p = func_000D6BD0(0x24)) != 0) {
        TObject_Construct(p, a);
        p->f1C = D_0085BD70;
        p->f20 = func_000D6BD0(1);
        p->v0 = D_00872714;
        D_00873904 = id;
        D_008738FC = p;
        D_00873900 = 0;
        func_000E5580(p, 4);
    }
    return p;
}
