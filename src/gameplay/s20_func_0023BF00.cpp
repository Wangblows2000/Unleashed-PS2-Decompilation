#include "common.h"
extern "C" int func_00681890(void* a, void* b);
struct T { char pad[0x70]; u32 flags; };
extern "C" int func_0023BF00(u8* self, void* x) {
    if (*self) {
        if (x && func_00681890(x, self + 0x48)) return 0;
        T* t = *(T**)(self + 4);
        if (t) return (t->flags & 0x80000000) != 0;
    }
    return 0;
}
