#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_00168CE0(int);
extern "C" int func_00182E40(int);
extern "C" CVector func_001F9C90(int);
extern "C" CVector func_001F9C80(int);
extern "C" CVector func_001F9CF0(int);
extern "C" CVector func_000DB420(int, CVector);
extern "C" void func_00482E80(int a0, int a1, int a2, int a3) {
    int s0 = func_00182E40(func_00168CE0(a0));
    func_000DB420(a2, func_001F9C90(s0));
    func_000DB420(a3, func_001F9C80(s0));
    func_000DB420(a1, func_001F9CF0(s0));
}
