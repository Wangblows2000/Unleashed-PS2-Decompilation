#include "common.h"
class UnkVirt_000E6360 {
public:
    char pad[0x10];
    virtual void v0();
    virtual void v1();
    virtual s32 v2();
};
struct S {
    char pad0[0x8];
    UnkVirt_000E6360* m8;
    s32 mC;
    s32 m10;
    char pad14[0x1C - 0x14];
    s32 m1C;
};
extern "C" s32 D_0087C570[];
extern "C" char D_007A6FA0[];
extern "C" void func_000E5B50(S*);
extern "C" void* func_000E5920();
extern "C" void func_000E52E0(void*);
extern "C" void* func_000E65A0();
extern "C" s32 func_000D4BE0(void*, char*, s32, s32);
extern "C" s32 func_000D4EC0(void*, s32, void**);
extern "C" void func_000D6700(void*);
inline void stepA(S* self) {
    switch (self->mC) {
    case 0:
        func_000E5B50(self);
        func_000E52E0(func_000E5920());
        self->m10 = 1;
        break;
    case 1:
        self->m10 = 2;
        break;
    case 2:
        if (self->m8) self->m10 = 3;
        else self->m10 = 4;
        break;
    case 3:
        if (self->m8 && self->m8->v2()) self->m10 = 4;
        break;
    case 4:
        break;
    }
}
extern "C" s32 func_000E6360(S* self) {
    stepA(self);
    switch (self->m1C) {
    case 0: {
        for (s32 i = 0; i < 6; i++) D_0087C570[i] = -1;
        self->m1C = 1;
        break;
    }
    case 1:
        if (func_000E65A0()) {
            for (s32 i = 0; i < 6; i++) D_0087C570[i] = func_000D4BE0(func_000E65A0(), D_007A6FA0, 0, 0xB);
        }
        self->m1C = 2;
        break;
    case 2: {
        s32 cnt = 0;
        for (s32 i = 0; i < 6; i++) {
            s32* p = &D_0087C570[i];
            s32 h = *p;
            if (h == -1) {
                cnt++;
            } else {
                void* tmp;
                switch (func_000D4EC0(func_000E65A0(), h, &tmp)) {
                case 0:
                    break;
                case 1:
                    *p = -1;
                    if (tmp) {
                        func_000D6700(tmp);
                        tmp = 0;
                    }
                    break;
                }
            }
            if (cnt == 6) self->m1C = 1;
        }
        break;
    }
    }
    return 0;
}
