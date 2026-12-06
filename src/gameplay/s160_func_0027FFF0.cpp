#include "common.h"
class UnkAlloc_0027FFF0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(void* p); };
extern "C" UnkAlloc_0027FFF0* func_0028DEE0();
class CSDLIB_CPlatform { public: virtual ~CSDLIB_CPlatform(); static void operator delete(void* p) { func_0028DEE0()->v4(p); } };
CSDLIB_CPlatform::~CSDLIB_CPlatform() {}
