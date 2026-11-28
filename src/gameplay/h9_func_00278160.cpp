#include "common.h"
class H9Iface_00278160 { public: virtual s32 v0(); virtual s32 v1(); virtual s32 v2(); virtual s32 v3(); virtual s32 v4(); };
extern "C" s32 func_00278160(u8* self) {
    H9Iface_00278160* p = *(H9Iface_00278160**)(self + 0xD0);
    return (p != 0) ? p->v4() : 0;
}
