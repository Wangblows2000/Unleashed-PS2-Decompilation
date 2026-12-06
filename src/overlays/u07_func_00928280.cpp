#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct S928280 {
    u8 p0[0x4D0];
    u8 u4D0[0x594 - 0x4D0];
    void* u594;
    u8 p598[0x9E0 - 0x598];
    u8 u9E0[0xA20 - 0x9E0];
    s32 uA20;
};
extern "C" u8 D_00944EB0[];
extern "C" void func_0090E620(S928280* s);
extern "C" void func_0039CCF0(void* p, void* n, void* a, void* b);
extern "C" CVector_ENM_DAY func_001F9D00(void* p);
extern "C" void func_0023B040(S928280* s, s32 a, void* b);
extern "C" void func_00928280(S928280* s) {
    func_0090E620(s);
    if (s->uA20 != 0) {
        if (s->u594 != 0) {
            func_0039CCF0(s->u594, D_00944EB0, s->u9E0, s->u4D0);
        }
        CVector_ENM_DAY v = func_001F9D00(s->u9E0);
        func_0023B040(s, s->uA20, s->u9E0);
    }
}
