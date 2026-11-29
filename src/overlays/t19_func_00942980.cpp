#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_00866548 {
public:
    f32 x, y, z;
    C_00866548(const C_00866548& o) { func_001F9760(this, &o); }
    virtual ~C_00866548() {}
};
struct M { char b[0x40]; };
extern "C" char* D_00872F48;
extern "C" void func_00942430(M* m, char* s, f32 a);
extern "C" C_00866548 func_001F9D00(void* p);
extern "C" s32 func_00942980(char* self, f32 r) {
    if (r < 0.0f) return 1;
    C_00866548 a(*(C_00866548*)(D_00872F48 + 0xD0));
    M m;
    func_00942430(&m, self, 0.0f);
    C_00866548 b = func_001F9D00(self + 0x4D0);
    f32 h = r / 2.0f;
    f32 d = h + (a.y - b.y);
    if (d > 0.0f && d < r + h) return 1;
    return 0;
}
