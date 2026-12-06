#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_MORAY() {}
};
struct T { u8 p0[4]; u16 h4; u8 p6[0x65C - 6]; s32 w65C; };
struct S {
    u8 p0[0xCE8]; void* pCE8; u8 pCEC[0xCFC - 0xCEC]; s32 wCFC; u8 pD00[0xD74 - 0xD00]; T* pD74[4];
};
extern "C" CVector_MORAY D_007C2DD0;
extern "C" s32 func_00994540(T*, CVector_MORAY*);
extern "C" void func_009A1390(void*, CVector_MORAY*, f32, f32);
extern "C" void func_0098C610(S* s) {
    for (u32 i = 0; i < 4; i++) {
        if (s->pD74[i] != 0) {
            if (s->wCFC == 0) s->wCFC = s->pD74[i]->w65C;
            CVector_MORAY v(D_007C2DD0);
            if (func_00994540(s->pD74[i], &v) == 1) {
                func_009A1390(s->pCE8, &v, 2.0f, 30.0f);
            }
            if ((s->pD74[i]->h4 & 1) == 1) s->pD74[i] = 0;
        }
    }
}
