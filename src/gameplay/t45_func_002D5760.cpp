#include "common.h"
struct M2D5760 { f32 m[16]; };
struct S2D5760 { char pad[0x20]; void* p; f32 f24; f32 f28; u8 on; };
extern "C" f32 D_008716F4;
extern "C" char* func_002D6230(void* p);
extern "C" M2D5760 func_001EF2E0(void* p);
extern "C" void func_002D57E0(S2D5760* s, const M2D5760& m);
extern "C" void func_002D59A0(S2D5760* s, void* a);
extern "C" void func_002D5760(S2D5760* s, void* a) {
    if (s->on) {
        char* r = func_002D6230(s->p);
        if (s->f24 > s->f28 + D_008716F4) {
            s->f28 = s->f24;
            func_002D57E0(s, func_001EF2E0(*(void**)(r + 0xD0)));
        }
        func_002D59A0(s, a);
    }
}
