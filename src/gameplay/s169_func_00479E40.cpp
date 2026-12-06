#include "common.h"
class CVector { public: f32 x, y, z; CVector() {} virtual ~CVector() {} };
extern "C" void func_001F9760(CVector*);
extern "C" void func_00479E90(char*, CVector*);
extern "C" void func_00479E40(char* s) {
    CVector v;
    func_001F9760(&v);
    func_00479E90(s + 0x1B0, &v);
}
