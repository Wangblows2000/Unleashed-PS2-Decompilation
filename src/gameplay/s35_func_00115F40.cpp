#include "common.h"
struct V3 { f32 v[3]; };
extern "C" V3 func_001F97A0(void* p);
extern "C" s32 func_001160F0(void* e, V3 p);
struct L115F40 { char pad[8]; s32 n; };
extern "C" s32 func_00115F40(char* t, void* p, s32 key) {
    char* e = *(char**)(t + 8);
    s32 best = -1;
    for (s32 i = 0; i < (*(L115F40**)(t + 4))->n; i++, e += 0xA0) {
        if (key == 9 || *(s16*)e == key) {
            V3 v; v = func_001F97A0(p);
            if (func_001160F0(e, v)) {
                if (best < 0 || *(s16*)(e + 0x5C) < best) best = *(s16*)(e + 0x5C);
            }
        }
    }
    return best;
}
