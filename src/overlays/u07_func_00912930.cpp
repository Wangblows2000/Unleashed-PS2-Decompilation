#include "common.h"
struct E912930 { s32 on; s32 type; f32 t; };
struct S912930 {
    u8 p0[0x994];
    s32 u994;
    u8 p998[0xA8C - 0x998];
    void* uA8C;
    u8 pA90[0xBD4 - 0xA90];
    s32 uBD4;
    u8 pBD8[0xD40 - 0xBD8];
    s32 uD40;
    E912930* uD44;
};
extern "C" f32 func_00238420(void* p);
extern "C" void func_009166E0(S912930* s, s32 n);
extern "C" void func_00912930(S912930* s) {
    if (s->u994 == 3) {
        s32 it = (s32)func_00238420(s->uA8C);
        s32 best = -1;
        f32 mn = 1000000;

        for (s32 i = 0; i < s->uD40; i++) {
            if (s->uD44[i].on != 0) {
                if (!((f32)it < s->uD44[i].t)) {
                    if (!(mn <= s->uD44[i].t)) {
                        mn = s->uD44[i].t;
                        best = i;
                    }
                }
            }
        }
        if (best >= 0) {
            switch (s->uD44[best].type) {
            case 1:
                func_009166E0(s, 8);
                break;
            case 2:
                s->uBD4 = 1;
                func_009166E0(s, 5);
                break;
            case 3:
                s->uBD4 = 1;
                func_009166E0(s, 6);
                break;
            case 4:
                func_009166E0(s, 7);
                break;
            }
            s->uD44[best].on = 0;
        }
    }
}
