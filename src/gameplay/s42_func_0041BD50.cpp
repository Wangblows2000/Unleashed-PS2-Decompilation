#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" void func_001F9760(CVector* v);
extern "C" void func_004E3B30(void* t, CVector* v, f32 a, f32 b);
extern "C" void func_0041BD50(char* t, f32 a, f32 b) {
    CVector v;
    func_001F9760(&v);
    func_004E3B30(t + 8, &v, a, b);
}
