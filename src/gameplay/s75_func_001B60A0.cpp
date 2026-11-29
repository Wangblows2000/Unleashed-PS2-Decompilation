#include "common.h"
struct Unk2D { char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
  virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
  virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); };
struct Holder { char pad[0x1C]; Unk2D* o; };
struct Ent { char pad[0x3FC]; };
extern "C" void* func_00164070(void*);
extern "C" s32 func_0018FD90(void*);
extern "C" s32 func_001DC4D0(void*);
extern "C" Unk2D* func_002D6400(void*, s32);
extern "C" void func_001B60A0(void* a, s32 f) {
    char* s0 = (char*)func_00164070(a);
    if (func_0018FD90(s0) && func_001DC4D0(s0)) {
        func_002D6400(s0 + 0x3FC, 0xC)->v14();
        func_002D6400(s0 + 0x3FC, 0xB)->v14();
    } else if (f) {
        func_002D6400(s0 + 0x3FC, 0xC)->v14();
        func_002D6400(s0 + 0x3FC, 0xB)->v15();
    } else {
        func_002D6400(s0 + 0x3FC, 0xC)->v15();
        func_002D6400(s0 + 0x3FC, 0xB)->v14();
    }
}
