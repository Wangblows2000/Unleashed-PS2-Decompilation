#include "common.h"
extern "C" void func_000D6BF0(void*);
struct CVector_DRAGOON { f32 x, y, z; CVector_DRAGOON(); virtual ~CVector_DRAGOON() {} };
struct UnkS_009945D0 {
    CVector_DRAGOON m0; u8 pad[0x20]; CVector_DRAGOON m30, m40, m50, m60;
    ~UnkS_009945D0();
    void operator delete(void* p) { func_000D6BF0(p); }
};
UnkS_009945D0::~UnkS_009945D0() {}
