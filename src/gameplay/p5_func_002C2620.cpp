#include "common.h"
extern "C" void func_002C03B0(void* p);
extern "C" s32 func_00504B80(void* p);
extern "C" void func_00504D20(void* p);
struct S_002C2620 { u8 active; char pad[3]; void* a; void* b; void* c; };
extern "C" s32 func_002C2620(S_002C2620* s) {
    if (s->c == 0 || s->a == 0 || s->b == 0) return 0;
    if (!func_00504B80(s->c)) return 0;
    func_00504D20(s->c);
    func_002C03B0(s->b);
    s->active = 1;
    return 1;
}
