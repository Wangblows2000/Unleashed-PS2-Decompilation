/* w17: ENM_NIGH 0x008D0CF0, 244 bytes. Release three cached members (two refcounted polymorphic objects and one plain polymorphic object) and call a helper; roles TENTATIVE. */
#include "common.h"
struct W17Ref { virtual ~W17Ref(); u16 a; s16 cnt; };
struct W17Host { u8 p[0xA68]; W17Ref* r0; W17Ref* o; W17Ref* r1; };
extern "C" void func_0023ACA0(void* p);
extern "C" void func_008D0CF0(W17Host* s) {
    W17Ref* p = s->r0;
    if (p) {
        if (p->a != 0) {
            if (--p->cnt == 0) {
                delete p;
            }
        }
        s->r0 = 0;
    }
    if (s->o) {
        delete s->o;
        s->o = 0;
    }
    W17Ref* q = s->r1;
    if (q) {
        if (q->a != 0) {
            if (--q->cnt == 0) {
                delete q;
            }
        }
        s->r1 = 0;
    }
    func_0023ACA0(s);
}
