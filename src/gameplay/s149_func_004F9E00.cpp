#include "common.h"
struct P { int c0; int c1; char* c2; };
struct O { char pad[0xB4]; P* p; };
extern "C" void* func_000D6550(int, int, int, int);
extern "C" void func_000D6700(void*);
extern "C" void func_00681F90(char*, const char*, int);
extern "C" void func_0067ECC8(void*, int, int);
extern "C" void func_004F9E00(char* self, int n) {
    O* o = (O*)self;
    if (n >= 0) {
        if (o->p->c1 == 0) {
            o->p->c1 = n;
            if (o->p->c2 == 0) o->p->c2 = (char*)func_000D6550(o->p->c1 * 36, 0, 0, 0);
        } else {
            int i = 0;
            int s2 = o->p->c0;
            goto test;
        body:
            {
                char* src = self + i * 64;
                int off = s2 * 36;
                func_00681F90(o->p->c2 + off, src + 0xE0, 0x20);
                *(int*)(o->p->c2 + off + 0x20) = *(int*)(src + 0xD0);
                i++;
                s2++;
            }
        test:
            if (i < n) goto body;
            o->p->c0 += n;
        }
        if (o->p->c0 != o->p->c1) return;
    } else {
        P* q = o->p;
        q->c0 = 0;
        q->c1 = 0;
        if (q->c2) { func_000D6700(q->c2); q->c2 = 0; }
    }
    func_0067ECC8(self + 0x4C, 0, 0x40);
    func_0067ECC8(self + 0xC0, 0, 0x280);
    o->p = 0;
}
