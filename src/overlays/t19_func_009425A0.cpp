#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct M { char b[0x40]; };
extern "C" void* func_000D6BD0(unsigned int n);
inline void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct CC_0093E150 { u8 raw[0x110]; CC_0093E150(const M& m, void* p, f32 a, f32 k, f32 b); };
extern "C" void func_009422F0(char* s);
extern "C" void func_00942430(M* m, char* s, f32 a);
extern "C" CVector_ENM_NIGH func_001F9C80(M* m);
extern "C" void func_001F9D10(M* m, CVector_ENM_NIGH* v);
extern "C" void func_001FA490(void* d, M* s);
extern "C" void func_009425A0(char* self, f32 k) {
    if (*(s32*)(self + 0xA14) >= 0) return;
    func_009422F0(self);
    M m2;
    {
        M m;
        func_00942430(&m, self, 0.6f);
        CVector_ENM_NIGH v = func_001F9C80(&m);
        v.y = 0.0f;
        func_001F9D10(&m, &v);
        func_001FA490(&m2, &m);
    }
    f32 a = 0.0f;
    s32 t = *(s32*)(self + 0xA00);
    if (t == 1) {
        a = *(f32*)(self + 0xA04);
    } else if (t == 2) {
        a = -*(f32*)(self + 0xA04);
    }
    f32 b = *(f32*)(self + 0x9E4) / 10.0f;
    *(CC_0093E150**)(self + 0xC68) = new CC_0093E150(m2, self + 0xA14, a, k, b);
}
