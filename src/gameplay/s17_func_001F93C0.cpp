#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" void func_001F94C0(CVector*);
extern "C" void func_00517F30(CVector*, int);
extern "C" void func_001F9760(char*, CVector*);
extern "C" int func_001F93C0(char* self, int a) {
    CVector o;
    func_001F94C0(&o);
    func_00517F30(&o, a);
    extern u8 D_0084A2C0[]; *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &o);
    return 0;
}
