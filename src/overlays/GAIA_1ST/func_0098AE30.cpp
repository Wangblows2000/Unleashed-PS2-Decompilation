#include "common.h"
struct U { u8 p0[0xFF7]; u8 unkFF7; };
struct T;
extern "C" U* func_00164070(T* s);
extern "C" void func_0098AE60(T* s);
extern "C" void func_0098AE30(T* s) {
    func_00164070(s)->unkFF7 = 0;
    func_0098AE60(s);
}
