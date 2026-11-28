#include "common.h"
struct Obj { char pad[0x130]; u8* f130; };
struct Src { int f0; int f4; char pad[0xE8]; int fF0; };
extern "C" void func_00529110(void*, int, int, int);
extern "C" void func_005182E0(void*, void*);
extern "C" int func_000DB470(Obj* o, char* buf, Src* s) {
    if (o->f130) {
        if (s) {
            if (s->fF0) {
                int v = s->fF0;
                func_00529110(buf, s->f4, v, 0);
                u8* p = o->f130;
                int i = 0;
                goto test;
                body:
                if (*p != 0xFF) func_005182E0(buf + ((*p & 0xFF) << 6), buf + (i << 6));
                i++;
                p++;
                test:
                if (*p != 0xFE) goto body;
                return 1;
            }
        }
    }
    return 0;
}
