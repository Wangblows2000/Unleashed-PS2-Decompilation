#include "common.h"
extern "C" s32 func_002F37E0(void* p);
extern "C" void func_002F3830(void* p, s32* v);
struct S2528B0 { char pad[0x80]; s32 head; };
extern "C" s32 func_002528B0(S2528B0* s, s32 a) {
    s32 idx = s->head;
    for (s32 i = 0; i < 32; i++) {
        if (a == func_002F37E0((char*)s + idx * 4)) return 1;
        idx = (idx + 1) & 0x1F;
    }
    func_002F3830((char*)s + s->head * 4, &a);
    s->head = (s->head + 1) & 0x1F;
    return 0;
}
