#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct M { char b[0x40]; };
extern "C" void func_00942430(M* m, f32 a);
extern "C" CVector_ENM_NIGH func_001F9C80(M* m);
extern "C" void func_001F9D10(M* m, CVector_ENM_NIGH* v);
extern "C" void func_001FA490(void* d, M* s);
extern "C" s32 func_00942530(void* self) {
    M m;
    func_00942430(&m, 0.6f);
    CVector_ENM_NIGH v = func_001F9C80(&m);
    v.y = 0.0f;
    func_001F9D10(&m, &v);
    func_001FA490(self, &m);
    return 0;
}
