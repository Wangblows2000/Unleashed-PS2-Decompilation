#include "common.h"
extern "C" s32 D_00972D20[];
extern "C" s32 D_00972D00[];
extern "C" s32 func_00278A50(void*);
extern "C" void func_008D5A80(void*);
extern "C" s32 func_008D5A00(void*, s32*);
extern "C" void func_008DD1A0(void*, s32);
extern "C" s32 func_002F9560();
inline s32 NotIn(s32 id) {
    for (s32 i = 0; i < 5; i++) {
        if (id == D_00972D00[i]) return 0;
    }
    return 1;
}
extern "C" void func_008D4910(u8* self, s32 id) {
    s32 ok = 1;
    for (s32 i = 0; i < 5; i++) {
        if (id == D_00972D20[i]) ok = 0;
    }
    if (!func_00278A50(self) || !ok) {
        func_008D5A80(self + 0x109C);
    }
    s32 n;
    if (func_008D5A00(self + 0x109C, &n)) {
        if (*(s32*)(self + 0x10B0) == 0) {
            func_008DD1A0(self + 0xAB0, n);
        }
    } else if (func_002F9560() && NotIn(id)) {
        func_008DD1A0(self + 0xAB0, 1);
    } else {
        func_008DD1A0(self + 0xAB0, id);
    }
    *(u8*)(self + 0xA21) = 0;
}
