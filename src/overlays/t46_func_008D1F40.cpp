#include "common.h"
struct C_008621F8 {
    f32 x, y, z;
    C_008621F8(const C_008621F8& o);
    virtual ~C_008621F8() {}
};
extern "C" void func_001F9760(C_008621F8* d, const C_008621F8* s);
inline C_008621F8::C_008621F8(const C_008621F8& o) { func_001F9760(this, &o); }
struct Snd { u8 b0; u8 p1[3]; void* p4; };
extern "C" Snd* D_00873264;
extern "C" s8 D_00873F94;
extern "C" u8 D_009481A0[];
extern "C" u8 D_00948188[];
extern "C" u8* D_00872F48;
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p, s32 a);
extern "C" void func_00539F80(void* o, void* d, void* r);
extern "C" void func_002C5000(void* p, s32 id, s32 a, s32 b);
extern "C" s32 func_002C5D30(s32 id, C_008621F8* v, s32 a, s32 b, f32 f);
extern "C" void func_002C50D0(void* p, s32 id, C_008621F8* v);
inline Snd* GetSnd() {
    if (D_00873264 == 0) {
        if (D_00873F94 == 0) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_00948188);
            D_00873F94 = 1;
        }
        D_00873264 = (Snd*)D_009481A0;
    }
    return D_00873264;
}
extern "C" void func_008D1F40(u8* o, s32* p, s32 mode, s32 keep) {
    s32 id;
    if (mode == 2 && (id = *p) != -1) {
        Snd* m = GetSnd();
        if (m && m->b0 && m->p4) func_002C5000(m->p4, id, -1, -1);
        *p = -1;
    } else if (*(s32*)(D_00872F48 + 0x34) == 0) {
        C_008621F8 c(*(C_008621F8*)(o + 0x520));
        if (mode == 0 && *p == -1) {
            if (keep) {
                *p = func_002C5D30(p[1], &c, 0, 0, 500.0f);
            } else {
                func_002C5D30(p[1], &c, 0, 0, 500.0f);
            }
        } else if (mode == 1 && (id = *p) != -1) {
            Snd* m = GetSnd();
            if (m && m->b0 && m->p4) func_002C50D0(m->p4, id, &c);
        }
    }
}
