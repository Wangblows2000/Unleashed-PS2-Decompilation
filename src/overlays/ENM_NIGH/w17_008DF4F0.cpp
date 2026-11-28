/* w17: ENM_NIGH 0x008DF4F0, 196 bytes. Release three cached members: a polymorphic object at +0x990 (unregistered first), a handle at +0x994, and a refcounted polymorphic object at +0x998; roles TENTATIVE. */
/* w17: ENM_NIGH 0x008DF4F0, 196 bytes. Release three cached members: a polymorphic object at +0x990 (unregistered first), a handle at +0x994, and a refcounted polymorphic object at +0x998; roles TENTATIVE. */
#include "common.h"
struct W17Ref { virtual ~W17Ref(); u16 a; s16 cnt; };
struct W17Host { u8 p[0x990]; W17Ref* o990; void* h994; W17Ref* o998; };
extern "C" void* D_00872F48;
extern "C" void func_001ECFC0(void* reg, W17Ref* p);
extern "C" void func_005F4340(void* h);
extern "C" void func_008DF4F0(W17Host* s) {
    if (s->o990) {
        func_001ECFC0(D_00872F48, s->o990);
        if (s->o990) { delete s->o990; s->o990 = 0; }
        s->o990 = 0;
    }
    if (s->h994) {
        func_005F4340(s->h994);
        s->h994 = 0;
    }
    W17Ref* p = s->o998;
    if (p) {
        if (p->a != 0) {
            if (--p->cnt == 0) {
                delete p;
            }
        }
        s->o998 = 0;
    }
}
