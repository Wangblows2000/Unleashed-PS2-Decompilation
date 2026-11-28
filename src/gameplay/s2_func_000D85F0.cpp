#include "common.h"
extern "C" void func_000D6BF0(void* p);
extern "C" s32 D_00872C00;
inline void operator delete(void* p) { func_000D6BF0(p); }
class C_0084A260 { public: virtual ~C_0084A260(); };
C_0084A260::~C_0084A260() { D_00872C00 = 0; }
