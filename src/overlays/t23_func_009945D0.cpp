#include "common.h"
extern "C" void func_000D6BF0(void*);
struct C_0086E170 { f32 x, y, z; C_0086E170(); virtual ~C_0086E170() {} };
struct UnkS_009945D0 {
    C_0086E170 m0; u8 pad[0x20]; C_0086E170 m30, m40, m50, m60;
    ~UnkS_009945D0();
    void operator delete(void* p) { func_000D6BF0(p); }
};
UnkS_009945D0::~UnkS_009945D0() {}
