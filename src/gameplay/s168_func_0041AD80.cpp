#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_001F9D00(void* p);
extern "C" void func_001F80F0(void* s, const CVector& v);
extern "C" void func_0041AD80(char* s) { func_001F80F0(s, func_001F9D00(s + 0xC0)); }
