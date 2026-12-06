#include "common.h"
struct V4 { f32 x; f32 y; f32 z; s32 w; };
struct W { u8 b[0x10]; };
struct T { f32 a; f32 b; u8 p8[8]; s32 u10; };
struct S;
struct E { void* p; u8 p4[4]; s32 id; u8 pC[4]; inline void Set(S* s, W& w, void* m, s32 k); };
struct S { u8 p[0x4D0]; u8 u4D0[0x59C - 0x4D0]; E e[3]; };
extern "C" T D_0099F340[];
extern "C" void* D_00872F58;
extern "C" void* D_00872FA4;
extern "C" void func_00279180(void*);
extern "C" void func_0023AD20(void*);
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" void* hkpBoxShape_Construct(void*, V4*, f32);
extern "C" void func_00993B40(W*, s32);
extern "C" s32 func_0023AD70(void*, W*, void*, void*, void*);
extern "C" void func_009968C0(W*, s32);
extern "C" void func_0023B100(void*, s32, s32, s32);
extern "C" void func_0023B0A0(void*, s32);
static inline void* Alloc() {
    void* m = func_00552A30(D_00872F58, 0x30, 0x26);
    *(u16*)((u8*)m + 4) = 0x30;
    return m;
}
inline void E::Set(S* s, W& w, void* m, s32 k) {
    p = m;
    func_00993B40(&w, k);
    id = func_0023AD70(s, &w, p, D_00872FA4, s->u4D0);
    func_009968C0(&w, -1);
    func_0023B100(s, 0, id, 0);
}
extern "C" void func_0099A4F0(S* s) {
    func_00279180(s);
    func_0023AD20(s);
    for (u32 i = 0; i < 3; i++) {
        if (s->e[i].p == 0) {
            T* t = &D_0099F340[i];
            W w;
            V4 v;
            v.x = t->a / 2.0f;
            v.y = t->b / 2.0f;
            v.z = t->a / 2.0f;
            v.w = 0;
            void* m = Alloc();
            if (m) m = hkpBoxShape_Construct(m, &v, 0.05f);
            s->e[i].Set(s, w, m, t->u10);
        }
    }
    func_0023B0A0(s, 1);
}
