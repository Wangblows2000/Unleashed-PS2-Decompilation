#include "common.h"
class CVector;
extern "C" void func_001F94C0(CVector* p);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" f32 func_00229C00(int a, int b);
extern "C" void func_00229CA0(int a, f32 f, CVector* p);
extern "C" void func_00238F60(void* self, CVector* p);
extern "C" f32 func_00238770(void* self, CVector* a, CVector* b, int c);
extern "C" f32 func_00238B40(char* self, int i, int c) {
    f32 a = func_00229C00(*(int*)(self + 8), i);
    f32 b = func_00229C00(*(int*)(self + 8), i + 1);
    CVector v1;
    func_00229CA0(*(int*)(self + 8), a, &v1);
    func_00238F60(self, &v1);
    CVector v2;
    func_00229CA0(*(int*)(self + 8), b, &v2);
    func_00238F60(self, &v2);
    f32 t = func_00238770(self, &v1, &v2, c);
    return a + t * (b - a);
}
