#include "common.h"
struct G4CC8E0 { char pad[0x6DC]; char* base; };
extern "C" G4CC8E0* D_008737E0;
struct S4CC8E0 { char pad[0x290]; char buf[0x48]; s32 idx; char pad2[0x2F1 - 0x2DC]; u8 n; };
extern "C" void func_0067ECC8(void*, int, int);
extern "C" void func_0067EB10(void*, void*, int);
extern "C" void func_004CC8E0(S4CC8E0* s) {
    char* base = D_008737E0->base;
    func_0067ECC8(s->buf, 0, 0x40);
    func_0067EB10(s->buf, base + s->idx * s->n * 4, s->n * 4);
}
