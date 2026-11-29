#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" void func_001F80F0(void* s, const C_0084A2C0& v);
extern "C" void func_0041AD80(char* s) { func_001F80F0(s, func_001F9D00(s + 0xC0)); }
