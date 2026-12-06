#include "common.h"
struct lua_State;
extern "C" f32 fabsf(f32);
extern "C" s32 func_00119AD0(lua_State* L);
extern "C" s32 func_0030A6E0(s32* out, lua_State* L, s32 idx);
extern "C" s32 func_0030A700(f32* out, lua_State* L, s32 idx);
extern "C" void func_00116D90(lua_State* L, f32 v);
extern "C" s32 sq_throwerror(lua_State* L, const char* msg);
extern "C" char D_007D2A20[];
extern "C" s32 func_00309BB0(lua_State* L) {
    if (func_00119AD0(L) == 2) {
        s32 i;
        if (func_0030A6E0(&i, L, 2)) {
            func_00116D90(L, fabsf((f32)i));
            return 1;
        }
        f32 f;
        if (func_0030A700(&f, L, 2)) {
            func_00116D90(L, fabsf(f));
            return 1;
        }
    }
    return sq_throwerror(L, D_007D2A20);
}
