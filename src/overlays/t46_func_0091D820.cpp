#include "common.h"
struct CVector_ENM_DAY {
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct M { f32 m[16]; };
struct O {
    u8 p0[0x520]; u8 u520[0x10]; u8 u530[0x10];
    u8 p1[0x594 - 0x540]; void* u594;
    u8 p2[0xA70 - 0x598]; f32 uA70;
    u8 p3[0xA9C - 0xA74]; s32 uA9C[7];
    u8 p4[0xAC0 - 0xAB8]; M uAC0[7];
    u8 p5[0xD34 - 0xC80]; s32 uD34;
};
extern "C" const char* D_0093C050[];
extern "C" void func_001F8A30(M* out, void* a);
extern "C" void func_005188F0(M* m, void* p);
extern "C" s32 func_0039CCF0(void* p, const char* n, M* out, M* in);
extern "C" CVector_ENM_DAY func_001F9C50(M* m, s32 j);
extern "C" CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& v);
extern "C" void func_001F9BF0(M* m, s32 j, const CVector_ENM_DAY& v);
extern "C" CVector_ENM_DAY func_001F9D00(M* m);
extern "C" CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 f);
extern "C" void func_001F9D70(M* m, const CVector_ENM_DAY& v);
extern "C" M func_001FA500(const M& a, M* b);
extern "C" void func_001FA490(M* m, const M& a);
extern "C" CVector_ENM_DAY func_001FA620(M* m, const CVector_ENM_DAY& v);
extern "C" CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" void func_0023B040(O* s, s32 id, M* m);
extern "C" void func_0091D820(O* s) {
    M m;
    func_001F8A30(&m, s->u530);
    func_005188F0(&m, s->u520);
    for (s32 i = 0; i < 7; i++) {
        if (s->uA9C[i] < 0) continue;
        func_0039CCF0(s->u594, D_0093C050[i], &s->uAC0[i], 0);
        for (s32 j = 0; j < 3; j++) {
            func_001F9BF0(&s->uAC0[i], j, func_001F93C0(func_001F9C50(&s->uAC0[i], j)));
        }
        func_001F9D70(&s->uAC0[i], func_008CF250(func_001F9D00(&s->uAC0[i]), s->uA70));
        func_001FA490(&s->uAC0[i], func_001FA500(m, &s->uAC0[i]));
        if (i >= 5) {
            CVector_ENM_DAY v(0.5f * s->uA70, 0.0f, 0.0f);
            if (i == 5) v.x = -v.x;
            if (s->uD34 == 0) v.x = -v.x;
            func_001F9D70(&s->uAC0[i], func_008D0870(func_001F9D00(&s->uAC0[i]), func_001FA620(&s->uAC0[i], v)));
        }
        func_0023B040(s, s->uA9C[i], &s->uAC0[i]);
    }
}
