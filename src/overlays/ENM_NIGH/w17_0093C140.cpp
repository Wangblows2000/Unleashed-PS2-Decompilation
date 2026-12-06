/* w17: ENM_NIGH 0x0093C140, 260 bytes. When the slot at +0xA14 is empty, build a matrix and two derived blocks with helpers, fill a parameter block, allocate an object of 0x1480 bytes, construct it with a signed offset (positive, negated or zero by the mode at +0xA00) and the argument, and store it at +0xCC0; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct W17Q { f32 a, b, c, d; };
struct W17M { f32 m[16]; W17M() {} W17M(const W17M&) {} };
extern "C" W17M func_00942430(f32 f, u8* o);
extern "C" CVector_ENM_NIGH func_001F9D00(W17M* m);
extern "C" W17Q func_001F8B90(W17M* m);
extern "C" void func_00265B90(void* b, s32 n, u32 f, void* a, void* c);
extern "C" void* func_000D6BD0(s32 n);
extern "C" void* EnmEggFlameCycloneNight_Construct_ENM_NIGH(void* p, void* b, void* s, f32 a, f32 c);
extern "C" void func_0093C140(u8* self, f32 dt) {
    if (*(s32*)(self + 0xA14) >= 0) return;
    W17M m = func_00942430(0.0f, self);
    u8 b[0x48];
    f32 off = 0.0f;
    if (*(s32*)(self + 0xA00) == 1) off = *(f32*)(self + 0xA04);
    else if (*(s32*)(self + 0xA00) == 2) off = -*(f32*)(self + 0xA04);
    CVector_ENM_NIGH v = func_001F9D00(&m);
    const W17Q& q = func_001F8B90(&m);
    func_00265B90(b, 0x48, 0x10030005, &v, (void*)&q);
    *(s32*)(b + 0x3C) = 0;
    *(s32*)(b + 0x2C) = 1;
    *(f32*)(b + 0x38) = 3.0f;
    *(f32*)(b + 0x30) = *(f32*)(self + 0x9E4);
    void* p = func_000D6BD0(0x1480);
    if (p) p = EnmEggFlameCycloneNight_Construct_ENM_NIGH(p, b, self + 0xA14, off, dt);
    *(void**)(self + 0xCC0) = p;
}
