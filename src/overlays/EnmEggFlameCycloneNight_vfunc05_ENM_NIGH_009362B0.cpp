/* t26: ENM_NIGH 0x009362B0, 416 bytes. Draw the 32 particle slots at +0x250 (0x90 bytes each): set up the base matrix and colour, then for every active slot build its matrix from rotation and position and submit the model at +0x1F0; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_001F9760(void* d, const void* s);
struct M40 {
    f32 m[16];
    M40(const M40& o) { func_001FA490(this, &o); }
    M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; }
};
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_NIGH(const CVector_ENM_NIGH* o) { func_001F9760(this, o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
struct P9362B0 { u8 on; u8 pad1[0x1F]; V pos; u8 pad30[0x60]; };
struct S9362B0 { u8 pad0[0x1F0]; u8 model[0x20]; u8 u210[0x40]; P9362B0 parts[0x20]; };
extern "C" const M40 D_007C2DE0;
extern "C" f32 func_00937B10(S9362B0* s);
extern "C" f32 func_00937B30(S9362B0* s);
extern "C" f32 func_00937B50(S9362B0* s);
extern "C" void func_001F7FF0(M40* m);
extern "C" void func_001F9D70(M40* m, const V& v);
extern "C" void func_001F9E60(M40* m);
extern "C" void func_005316E0(s32 a, f32 r, f32 g, f32 b);
extern "C" void func_00531760(s32 a);
extern "C" void func_00531710(s32 a, f32 v);
extern "C" void func_000D9530(void* p);
extern "C" V func_00936450(P9362B0* p);
extern "C" void func_001FA070(M40* m, const V& v);
extern "C" void func_000D9CF0(M40* m, void* model, u32 a, u32 b);
extern "C" void EnmEggFlameCycloneNight_vfunc05_ENM_NIGH(S9362B0* s) {
    f32 r = func_00937B10(s);
    f32 g = func_00937B30(s);
    f32 b = func_00937B50(s);
    M40 base(D_007C2DE0);
    M40 m(D_007C2DE0);
    func_001F7FF0(&base);
    func_001F9D70(&base, V(0.0f, 0.0f, 0.0f));
    func_001F9E60(&base);
    func_005316E0(1, r, g, b);
    func_00531760(1);
    func_00531710(1, 1.0f);
    func_000D9530(s->u210);
    for (s32 i = 0; i < 0x20; i++) {
        u8* e = (u8*)s + i * 0x90;
        s32 on = e[0x250] != 0;
        if (on) {
            m = base;
            func_001FA070(&m, func_00936450((P9362B0*)(e + 0x250)));
            V pos((V*)(e + 0x270));
            func_001F9D70(&m, pos);
            func_000D9CF0(&m, s->model, 0x80000000, 0x02900002);
        }
    }
}
