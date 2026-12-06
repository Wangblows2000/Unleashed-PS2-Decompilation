#include "common.h"
extern "C" int D_00872C68;
class N { public: int p0; int flags; int id; int pc; N* next; int p14; virtual void v0(); virtual void v1(); N* child; };
extern "C" void DisplayerList_vfunc01(N* a) {
    N* n = a->child;
    D_00872C68 = 0;
    int last = -1;
    if (a->flags & 1) return;
    for (; n; n = n->next) {
        if (n->flags & 1) continue;
        if (last != n->id) {
            D_00872C68 = 0;
            last = n->id;
        } else {
            D_00872C68++;
        }
        n->v1();
    }
}
/* DisplayerList_vfunc01 was func_000D2E10 (address 0x000D2E10); evidence: analysis/naming/names.csv */
