// Family template: MW C++ non-virtual destructor of CD_@SELF@ with a user body: if the s8 flag at +1 equals 1 and
// the handle at +@N0@ is not -1, release it through func_@A0@(D_@A1@, handle) and set it to -1; then call
// func_@A2@(this). Deleting path calls operator delete. Class name is a placeholder; field names unknown.
// SYMBOL: __dt__11CD_@SELF@Fv
#include "common.h"
extern void* D_@A1@;
extern "C" void func_@A0@(void* mgr, s32 handle);
extern "C" void func_@A2@(void* self);
struct CD_@SELF@ {
    u8 unk0;
    s8 flag;
    u8 unk2[@N0@ - 2];
    s32 handle;
    ~CD_@SELF@();
};
CD_@SELF@::~CD_@SELF@() {
    if (flag == 1) {
        if (handle != -1) {
            func_@A0@(D_@A1@, handle);
            handle = -1;
        }
    }
    func_@A2@(this);
}
