#include "common.h"
extern "C" int func_00278A50(void*);
extern "C" int func_009144B0(char* self, char* out) {
    if (*(s32*)(self + 0x117C) == 0 || !func_00278A50(self) || *(s32*)(self + 0x1140) == 0 || *(s32*)(self + 0x1144) == 0) return 0;
    *(s32*)(out + 0x10) = 3;
    return 1;
}
