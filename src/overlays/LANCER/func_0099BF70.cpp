#include "common.h"
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_LANCER() {}
};
extern "C" CVector_LANCER func_001F9D00(const CVector_LANCER&);
extern "C" CVector_LANCER func_00214E20(void*);
extern "C" void func_001F92E0(void*, void*);
extern "C" void func_00214F30(void*, CVector_LANCER*);
extern "C" void func_001F9D70(void*, CVector_LANCER*);
struct O { u8 u0[0x5C]; void* u5C; u8 u60[0x10]; u8 p[0x240 - 0x70]; CVector_LANCER* u240; u8 p2[0x260 - 0x244]; f32 u260; u8 p3[4]; f32 u268; u8 p4[4]; u8 u270[0x10]; u8 u280[0x10]; };
extern "C" void func_0099BF70(O* s) {
    CVector_LANCER t = func_001F9D00(*s->u240);
    t.x = t.x + s->u260;
    t.z = t.z + s->u268;
    t.y = func_00214E20(s->u5C).y;
    func_001F92E0(&t, s->u270);
    func_001F92E0(s->u270, s->u280);
    func_00214F30(s->u5C, &t);
    func_001F9D70(s->u60, &t);
}
