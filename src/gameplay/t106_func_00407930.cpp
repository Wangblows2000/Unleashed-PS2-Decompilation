#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001FA490(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct M40 {
    f32 m[16];
    M40(const M40& o) { func_001FA490(this, &o); }
    M40(const void* o) { func_001FA490(this, o); }
    M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; }
};
struct Q40 { f32 v[4]; };
struct D40 { f32 x, y, z, w; Q40 q; f32 sx, sy, sz, sw; };
struct T407930 {
    char pad0[0x50];
    char o50[0x74 - 0x50];
    u8 b74;
    char pad75[0xA0 - 0x75];
    M40 mA0;
    f32 fE0;
    u8 bE4;
    char padE5[0x234 - 0xE5];
    void* p234;
    s32* p238;
    char pad23C[0x240 - 0x23C];
    s32 i240;
    f32 f244;
    char pad248[0x258 - 0x248];
    s32 i258;
    char pad25C[0x260 - 0x25C];
    f32 f260;
    char pad264[0x270 - 0x264];
    CVector v270;
    u8 b280;
    u8 b281;
    char pad282[2];
    f32 f284;
};
extern "C" char D_007C2DE0[];
extern "C" void func_0051D470(D40*, void*, s32, s32, f32);
extern "C" M40 func_001FA3D0(f32, f32, f32);
extern "C" M40 func_001FA450(f32, f32, f32);
extern "C" void Matrix4_Multiply_InPlace(M40*, const M40&);
extern "C" Q40 func_00516E40(const Q40&);
extern "C" M40 func_001FA1B0(const Q40&);
extern "C" void func_00406DF0(void*, CVector);
extern "C" void func_00406400(void*);
static inline M40 calc(T407930* s) {
    if (s->i258 < 0) return M40(D_007C2DE0);
    if (s->i240 < 0) return M40(D_007C2DE0);
    D40 d;
    func_0051D470(&d, s->p234, s->i258, s->p238[s->i240 * 2], s->f244);
    d.x *= 100.0f;
    d.y *= 100.0f;
    d.z *= 100.0f;
    d.y = d.y * -1.0f;
    M40 r(D_007C2DE0);
    Matrix4_Multiply_InPlace(&r, func_001FA3D0(d.sx, d.sy, d.sz));
    Matrix4_Multiply_InPlace(&r, func_001FA450(d.x, d.y, d.z));
    Matrix4_Multiply_InPlace(&r, func_001FA1B0(func_00516E40(d.q)));
    return r;
}
static inline void setMat(T407930* s, M40 m) { s->mA0 = m; s->bE4 = 1; }
static inline void setScale(T407930* s, f32 f) { s->fE0 = f; s->bE4 = 1; }
extern "C" void func_00407930(T407930* s) {
    if (s->b281) {
        M40 m = calc(s);
        f32 sc = s->f284 * s->f260;
        s->b74 = s->b280;
        s->bE4 = 1;
        func_00406DF0(s->o50, s->v270);
        setMat(s, m);
        setScale(s, sc);
        func_00406400(s->o50);
    }
}
