#include "common.h"
extern "C" char D_007F0E50[];
extern "C" char D_007F0E40[];
extern "C" char D_007F0E90[];
extern "C" char D_007F0EA0[];
struct H { char pad[4]; u16 h4; };
struct Obj { char pad[0x264]; H* p264; char m268[0x58]; char m2C0[4]; };
struct Flags { char pad[8]; s32 n8; };
extern "C" void* func_00364F90();
extern "C" s32 func_00367400(void* p);
extern "C" void func_003673F0(void* p, s32 n);
extern "C" s32 func_00217440(void* p, const char* s, s32 n);
extern "C" s32 func_002173B0(void* p, const char* s);
extern "C" void func_00217220(void* p);
extern "C" void func_00218350(void* p, const char* s, s32 n);
extern "C" void func_003432D0(H* p);
extern "C" s32 func_00216E60(void* p);
extern "C" void func_00216E70(void* p);
extern "C" void func_000FD190(void* p);
extern "C" f32 func_002181F0(void* p, const char* s);
extern "C" f32 func_00218290(void* p, const char* s);
extern "C" void func_00343AC0(H* p, f32 f);
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0(void*, s32);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" Flags* func_000E19A0(void* p);
extern "C" void func_00445C80(Obj* p);
extern "C" void func_003AFEE0(Obj* p);
extern "C" void* D_00872CC0;
extern "C" f32 D_00871C78;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_00890F80[];
static inline void* Mgr() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            __register_global_object(D_00874C40, (void*)func_000E16E0, D_00890F80);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
extern "C" void func_003B0530(Obj* self) {
    if (func_00367400(func_00364F90()) == 0) {
        const char* names[3] = { D_007F0E50, D_007F0E40, 0 };
        const char* n;
        for (s32 i = 0; (n = names[i]) != 0; i++) {
            if (func_00217440(self->m2C0, n, 0)) continue;
            if (func_002173B0(self->m2C0, n)) {
                func_003673F0(func_00364F90(), 2);
                func_00217220(self->m2C0);
                func_00218350(self->m2C0, D_007F0E50, 0);
                func_00218350(self->m2C0, D_007F0E40, 0);
                func_00218350(self->m2C0, D_007F0E90, 0);
                func_00218350(self->m2C0, D_007F0EA0, 0);
                if (self->p264) func_003432D0(self->p264);
                if (func_00216E60(self->m2C0)) func_00216E70(self->m2C0);
                if (self->p264) {
                    self->p264->h4 |= 1;
                    self->p264 = 0;
                }
                func_000FD190(self->m268);
            } else {
                f32 k = 1.0f + D_00871C78;
                f32 a = func_002181F0(self->m2C0, n);
                f32 r = a / func_00218290(self->m2C0, n);
                f32 v = 1.0f - r * k;
                if (v > 1.0f) v = 1.0f;
                if (v < 0.0f) v = 0.0f;
                if (self->p264) func_00343AC0(self->p264, v);
            }
        }
    } else {
        if (func_000E19A0(Mgr())->n8 & 1) {
            func_00445C80(self);
            func_003AFEE0(self);
            func_003673F0(func_00364F90(), 0);
        }
    }
}
