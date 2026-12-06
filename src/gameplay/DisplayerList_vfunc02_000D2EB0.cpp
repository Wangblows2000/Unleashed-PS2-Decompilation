#include "common.h"
class N { public: int f0; u32 f4; int f8; int fc; N* f10; int f14; virtual void v0(); virtual void v1(); N* f1C; };
struct O { int f0; u32 f4; int pad[5]; N* f1C; };
extern "C" u8 D_0087C2B0[];
extern s32 D_00872C68;
extern "C" int func_000E30B0(void*);
extern "C" void func_000E30C0(void*, int);
extern "C" void DisplayerList_vfunc02(O* o) {
    N* p = o->f1C;
    if (!(o->f4 & 1)) {
        int lk = func_000E30B0(D_0087C2B0);
        D_00872C68 = 0;
        int k = -1;
        for (; p; p = p->f10) {
            if (!(p->f4 & 1)) {
                if (k != p->f8) { D_00872C68 = 0; k = p->f8; }
                else D_00872C68++;
                p->v1();
            }
        }
        func_000E30C0(D_0087C2B0, lk);
    }
}
/* DisplayerList_vfunc02 was func_000D2EB0 (address 0x000D2EB0); evidence: analysis/naming/names.csv */
