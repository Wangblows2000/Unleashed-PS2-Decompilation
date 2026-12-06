// near miss: 3/41, block layout right; arg registers s/a/b in t0/a2/a3 not a2/a3/t0
#include "common.h"
struct S_00113A20 {
    char pad0[0x24];
    u32 f24;
    char pad28[0x68 - 0x28];
    void* f68;
    char pad6C[0x70 - 0x6C];
    void* f70;
    char pad74[0x110 - 0x74];
    char m110[0x10];
    char m120[0x10];
};
extern "C" {
void func_000D9580(void* a, void* b, void* c, void* d);
void func_000D9650(void* a, void* b, void* c);
void func_000D9720(void* a, void* b, void* c, void* d, s32 e);
void func_000D9B00(void* a, void* b, void* c);
}
extern "C" void func_00113A20(S_00113A20* s, void* a, void* b) {
    switch (s->f24 & 3) {
    default:
        func_000D9580(s->m120, s->f68, a, b);
        break;
    case 1:
        func_000D9650(s->m120, s->f68, s->m110);
        break;
    case 2:
        func_000D9720(s->m120, s->f70, a, b, 1);
        break;
    case 3:
        func_000D9B00(s->m120, s->f70, s->m110);
        break;
    }
}
