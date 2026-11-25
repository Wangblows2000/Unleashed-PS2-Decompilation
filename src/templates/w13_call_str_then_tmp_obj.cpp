// Family template (call order reversed from w13_tmp_obj_then_call_str): func_@A2@(this+@N1@, D_@A3@), then a
// by-value temporary returned by func_002194A0(this+@N0@, D_@A0@, D_@A1@, 1) is destroyed at
// once (its class C_00850390 has an inline destructor that restores its vtable and calls the out-of-line base
// destructor CD_00286430 with flag 0). D_@A0@/D_@A1@/D_@A3@ are strings
// (TENTATIVE). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W13_TMP_OBJ_STR
#define DEF_W13_TMP_OBJ_STR
struct CD_00286430 {
    virtual ~CD_00286430();
    u32 unk4;
};
struct C_00850390 : CD_00286430 {
    ~C_00850390() {}
};
extern "C" C_00850390 func_002194A0(void* obj, const char* a, const char* b, s32 n);
#endif
extern "C" char D_@A0@[];
extern "C" char D_@A1@[];
extern "C" char D_@A3@[];
extern "C" void func_@A2@(void* obj, const char* a);
extern "C" void func_@SELF@(u8* self) {
    func_@A2@(self + @N1@, D_@A3@);
    func_002194A0(self + @N0@, D_@A0@, D_@A1@, 1);
}
