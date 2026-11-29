#include "common.h"
extern "C" s32 func_001F8160(void*);
extern "C" void func_004C6060(void*, int);
extern "C" void func_004C62E0(void*);
extern "C" void func_004C5D60(char* self, f32 dt) {
    s32 i = 0;
    s32 cnt = 0;
    goto test;
body:
    {
        s32 bit = 1 << i;
        char* e = self + (i << 2);
        if (func_001F8160(*(void**)(e + 0x19C)) == 0) {
            if (*(u8*)(self + 0x263) & bit) {
                cnt++;
            } else {
                f32* p = (f32*)(e + 0x268);
                f32 f = *p + dt;
                *p = f;
                if (f >= 0.2f) {
                    *p = 0.2f;
                    *(u8*)(self + 0x263) |= bit;
                    func_004C6060(self, 1);
                    func_004C62E0(self);
                }
            }
        }
        i++;
    }
test:
    if (i < *(u8*)(self + 0x262)) goto body;
    if (!(cnt < *(u8*)(self + 0x262))) {
        *(u8*)(self + 0x260) = 3;
        *(u8*)(self + 0x261) = 0;
    }
}
