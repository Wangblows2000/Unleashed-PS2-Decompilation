#include "common.h"
class C_00866548 {
public:
    f32 x, y, z;
    virtual ~C_00866548() {}
};
struct M { char b[0x40]; };
extern "C" void func_00942430(M* m, f32 a);
extern "C" C_00866548 func_001F9C80(M* m);
extern "C" void func_001F9D10(M* m, C_00866548* v);
extern "C" void func_001FA490(void* d, M* s);
extern "C" s32 func_00942530(void* self) {
    M m;
    func_00942430(&m, 0.6f);
    C_00866548 v = func_001F9C80(&m);
    v.y = 0.0f;
    func_001F9D10(&m, &v);
    func_001FA490(self, &m);
    return 0;
}
