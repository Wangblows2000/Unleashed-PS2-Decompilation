// Family template: Squirrel/SqPlus-style static-function dispatcher (STRONG HYPOTHESIS: SqPlus
// DirectCallFunction<Func>::Dispatch): StackHandler sa(v) (gettop 0x00119AD0); func = GetUserData(paramCount)
// (sq_getuserdata-like 0x001194F0, tag must be 0); return Call(*func, v, 2) = func_@A0@. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W3_UNKSTACKHANDLER
#define DEF_W3_UNKSTACKHANDLER
extern "C" {
s32 func_00119AD0(void* v);
s32 func_001194F0(void* v, s32 idx, void** p, void** tag);
}
struct UnkStackHandler {
    s32 _top;
    void* v;
    UnkStackHandler(void* vm) { v = vm; _top = func_00119AD0(v); }
    s32 GetParamCount() { return _top; }
    void* GetUserData(s32 idx, void* tag = 0) {
        if (idx > 0 && idx <= _top) {
            void* otag;
            void* up;
            if (func_001194F0(v, idx, &up, &otag) >= 0) {
                if (tag == otag) return up;
            }
        }
        return 0;
    }
};
#endif
extern "C" s32 func_@A0@(void* func, void* v, s32 index);
extern "C" s32 func_@SELF@(void* v) {
    UnkStackHandler sa(v);
    s32 paramCount = sa.GetParamCount();
    void** func = (void**)sa.GetUserData(paramCount);
    return func_@A0@(*func, v, 2);
}
