#include "common.h"
extern "C" u8 D_0084A2C0[];
struct M { int a; char pad[0xC]; char v[0xC]; void* vt; int f20; int f24; u8 f28; };
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001DEA50(char* p, int a1, M* src) {
    *(int*)p = a1;
    M* m = (M*)(p + 0x10);
    m->a = src->a;
    m->vt = D_0084A2C0;
    func_001F9760(m->v, src->v);
    m->f20 = src->f20;
    m->f24 = src->f24;
    m->f28 = src->f28;
}
