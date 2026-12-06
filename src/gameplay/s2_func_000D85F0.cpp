#include "common.h"
extern "C" void func_000D6BF0(void* p);
extern "C" s32 D_00872C00;
inline void operator delete(void* p) { func_000D6BF0(p); }
class MObject { public: virtual ~MObject(); };
MObject::~MObject() { D_00872C00 = 0; }
