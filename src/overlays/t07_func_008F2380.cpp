#include "common.h"
struct CVector_ENM_DAY {
    u32 unk0[3];
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
struct M40 { u32 w[16]; M40(const M40& o); };
extern "C" M40 func_001F8A30(void* p);
extern "C" CVector_ENM_DAY func_001F9C80(const M40& m);
extern "C" CVector_ENM_DAY func_002791F0(void* self);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, void* b);
extern "C" M40 func_001FA2C0(s32 ang);
extern "C" CVector_ENM_DAY func_008D5DE0(const M40& m, const CVector_ENM_DAY& v);
extern "C" f32 func_001F96E0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" u8 func_008F2380(u8* self) {
    if (*(s32*)(self + 0xAB8) == 0) return 0;
    CVector_ENM_DAY a = func_001F9C80(func_001F8A30(self + 0x530));
    CVector_ENM_DAY b = func_008D0AE0(func_002791F0(self), self + 0x520);
    M40 r = func_001FA2C0(0x2AAA);
    CVector_ENM_DAY c = func_008D5DE0(r, a);
    f32 d0 = func_001F96E0(a, b);
    return d0 >= func_001F96E0(a, c);
}
