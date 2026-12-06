#include "common.h"
class H6G;
extern H6G* D_00872F70;
#pragma pack(push, 1)
struct H6Pk {
    s64 v;
};
#pragma pack(pop)
extern "C" void sq_pushobject(H6G* a, s64 v);
extern "C" void sq_pushstring(H6G* a, void* b, s32 c);
extern "C" s32 func_0011A500(H6G* a, s32 b);
extern "C" s32 func_001F5280(u8* self, void* a1) {
    s64 val = ((H6Pk*)(self + 4))->v;
    sq_pushobject(D_00872F70, val);
    sq_pushstring(D_00872F70, a1, -1);
    return func_0011A500(D_00872F70, -2) >= 0;
}
