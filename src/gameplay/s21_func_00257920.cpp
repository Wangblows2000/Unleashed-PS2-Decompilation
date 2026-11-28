#include "common.h"
struct E257920 { char pad[8]; void* f8; };
extern "C" E257920* func_000FDA10(void* o, s32 i);
extern "C" s32 func_00682150(void* a, s32 k);
struct S257920 { char pad[0x1C]; s32 n; };
extern "C" E257920* func_00257920(void* unused, S257920* o, s32 key) {
    s32 n = o->n;
    for (s32 i = 0; i < n; i++) {
        if (func_00682150(func_000FDA10(o, i)->f8, key)) {
            return func_000FDA10(o, i);
        }
    }
    return 0;
}
