// Family template: Lua getter method (this, L) returning whether the bound object is active.
// gettop(L) == 2: read string argument 2 with func_@A0@(&s, L, 2) (failure -> return -1); result is 0 when
// the `enabled` byte at +0 is clear or when s is non-null and differs from the name at +0x48 (func_00681890,
// strcmp-like), otherwise `obj (+4) && func_@A1@(obj)`. gettop(L) == 1: `enabled && obj && func_@A1@(obj)`.
// Variant of w12_lua_get_active_named with the object predicate out of line (bool).
// The predicates are inline members returning int (cf. w12_value_if_enabled_named for the out-of-line shape).
// The bool is pushed with func_00116D20 and 1 is returned; any other argument count returns -1.
// Field meanings TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_LUA_ACTIVE_CALL
#define DEF_W12_LUA_ACTIVE_CALL
struct lua_State;
extern "C" s32 func_00119AD0(lua_State* L);
extern "C" s32 func_00681890(const char* a, const char* b);
struct W12ActObj_CALL;
extern "C" bool func_@A1@(W12ActObj_CALL* obj);
struct W12ActSelf_CALL {
    u8 enabled;
    W12ActObj_CALL* obj;
    u8 unk8[0x40];
    char name[4];
    s32 IsActive() const {
        if (enabled) {
            if (obj) return func_@A1@(obj);
        }
        return 0;
    }
    s32 IsActive(const char* s) const {
        if (enabled) {
            if (s && func_00681890(s, name)) return 0;
            if (obj) return func_@A1@(obj);
        }
        return 0;
    }
};
extern "C" void func_00116D20(lua_State* L, u8 b);
#endif
extern "C" s32 func_@A0@(const char** out, lua_State* L, s32 idx);
extern "C" s32 func_@SELF@(W12ActSelf_CALL* self, lua_State* L) {
    s32 n = func_00119AD0(L);
    if (n == 2) {
        const char* s;
        if (func_@A0@(&s, L, 2)) {
            func_00116D20(L, self->IsActive(s));
            return 1;
        }
    } else if (n == 1) {
        func_00116D20(L, self->IsActive());
        return 1;
    }
    return -1;
}
