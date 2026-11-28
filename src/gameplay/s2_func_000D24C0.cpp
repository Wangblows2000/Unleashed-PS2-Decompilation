#include "common.h"
class G { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(void* p); };
extern "C" G* func_0028DEE0();
inline void operator delete(void* p) { func_0028DEE0()->v4(p); }
class C_0084A180 { public: s32 a; virtual ~C_0084A180(); };
C_0084A180::~C_0084A180() {}
