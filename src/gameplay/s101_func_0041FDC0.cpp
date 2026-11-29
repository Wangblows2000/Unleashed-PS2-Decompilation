#include "common.h"
extern "C" int func_00420280(void*);
extern "C" void func_0041FDC0(char* self, int kind, u32 idx, int val) {
    if (func_00420280(self)) {
        switch (kind) {
        case 0: *(int*)(self + (idx & 0xFFFF) * 4) = val; break;
        case 1: *(int*)((int)(((idx & 0xFFFF) << 2)) + (int)self + 0x210) = val; break;
        case 2: *(int*)((int)(((idx & 0xFFFF) << 2)) + (int)self + 0x180) = val; break;
        case 3: *(int*)((int)(((idx & 0xFFFF) << 2)) + (int)self + 0x2D0) = val; break;
        }
    }
}
