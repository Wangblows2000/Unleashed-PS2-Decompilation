#include "common.h"
extern "C" void func_001F9760(void* self, const void* src);
struct CVector_ENM_DAY {
    u32 unk0[3];
    CVector_ENM_DAY(const CVector_ENM_DAY& s) { func_001F9760(this, &s); }
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
struct M40 { u32 w[16]; };
extern "C" M40 func_001F8A30(void* p);
extern "C" CVector_ENM_DAY func_001F9CA0(const M40& m);
extern "C" CVector_ENM_DAY func_008D0AE0(void* a, void* b);
extern "C" CVector_ENM_DAY func_001F93C0(CVector_ENM_DAY v);
inline const CVector_ENM_DAY& id(const CVector_ENM_DAY& x) { return x; }
extern "C" f32 func_001F96E0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" u8 func_008F2030(u8* self) {
    CVector_ENM_DAY a = func_001F9CA0(func_001F8A30(self + 0x530));
    CVector_ENM_DAY r = func_001F93C0(id(func_008D0AE0(self + 0xAE0, self + 0x520)));
    return func_001F96E0(a, r) > 0.0f;
}
