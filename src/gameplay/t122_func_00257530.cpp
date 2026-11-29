#include "common.h"
extern "C" {
void func_000D6BF0(void* p);
void func_000D6C10(void* p);
void func_000D6700(void* p);
}
struct E16 { char p[0xC]; void* c; };
struct E24a { char p[0xC]; void* c; char q[8]; };
struct E24b { char p[4]; void* c; char q[0x10]; };
struct E12 { char p[8]; void* c; };
struct X {
    char p0[0x80];
    E16* m80; E24a* m84; E24b* m88; void* m8C; E12* m90; E12* m94;
    s32 m98; s32 m9C; s32 mA0; s32 mA4; s32 mA8;
};
struct Self { char p0[0x34]; X* m34; };
inline void DelArr(void* p) { if (p) func_000D6C10((char*)p - 0x10); }
#define FREE(F, N) \
    if (self->m34->F) { \
        for (int i = 0; i < self->m34->N; i++) func_000D6BF0(self->m34->F[i].c); \
        if (self->m34->F) { DelArr(self->m34->F); self->m34->F = 0; } \
    }
extern "C" void func_00257530(Self* self) {
    if (!self->m34) return;
    FREE(m80, m98)
    FREE(m84, m9C)
    FREE(m88, mA0)
    if (self->m34->m8C) {
        if (self->m34->m8C) { DelArr(self->m34->m8C); self->m34->m8C = 0; }
    }
    FREE(m90, mA4)
    FREE(m94, mA8)
    if (self->m34) { func_000D6700(self->m34); self->m34 = 0; }
}
