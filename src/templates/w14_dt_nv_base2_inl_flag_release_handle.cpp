// Family template: MW C++ non-virtual destructor of CD_@SELF@ : UnkA (@N0@ bytes, trivial destructor), UnkB (at
// +@N0@, inline destructor: if the s8 flag at +@N1@ (absolute) equals 1 and the handle at +@N2@ (absolute) is not
// -1, release it through func_@A0@(D_@A1@, handle) and set it to -1; then call func_@A2@(this)). Deleting path
// calls operator delete. Class names are placeholders; field names unknown.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern void* D_@A1@;
extern "C" void func_@A0@(void* mgr, s32 handle);
extern "C" void func_@A2@(void* self);
struct UnkA_@SELF@ {
    u8 unk[@N0@];
};
struct UnkB_@SELF@ {
#if @N1@ - @N0@ > 0
    u8 unk0[@N1@ - @N0@];
#endif
    s8 flag;
    u8 unk2[@N2@ - @N1@ - 1];
    s32 handle;
    ~UnkB_@SELF@() {
        if (flag == 1) {
            if (handle != -1) {
                func_@A0@(D_@A1@, handle);
                handle = -1;
            }
        }
        func_@A2@(this);
    }
};
struct CD_@SELF@ : UnkA_@SELF@, UnkB_@SELF@ {
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {}
