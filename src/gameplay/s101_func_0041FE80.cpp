#include "common.h"
extern "C" int func_00420280(void*);
extern "C" int func_0041FE80(char* self, int kind, u32 idx) {
    if (func_00420280(self)) {
        switch (kind) {
        case 0: return *(int*)(self + (idx & 0xFFFF) * 4);
        case 2: return *(int*)((int)(((idx & 0xFFFF) << 2)) + (int)self + 0x180);
        case 1: return *(int*)((int)(((idx & 0xFFFF) << 2)) + (int)self + 0x210);
        case 3: return *(int*)((int)(((idx & 0xFFFF) << 2)) + (int)self + 0x2D0);
        default: return 0;
        }
    }
    return 0;
}
