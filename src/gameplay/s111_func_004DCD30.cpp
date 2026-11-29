#include "common.h"
class UnkVirt_004DCD30 { public: char pad[0x1C]; virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32(); virtual void* v33(); };
struct H { char pad[0xD0]; UnkVirt_004DCD30* o; };
struct K { char pad[0x1A8]; f32 f; };
extern "C" char* func_00164070(void*);
extern "C" void func_002D6320(void*, s32);
extern "C" void func_002F1870(void*, s32);
extern "C" void func_001832D0(void*, void*);
extern "C" void func_00161620(void*, s32, f32, s32);
extern "C" void func_0018A3D0(void*, f32, f32);
extern "C" u8 D_007C2DD0[];
extern "C" void func_004DCD30(void* p) {
    char* s = func_00164070(func_00164070(p));
    func_002D6320(s + 0x3FC, 0);
    func_002F1870(s + 0x410, 0);
    func_001832D0(s, D_007C2DD0);
    func_00161620(((H*)s)->o->v33(), 0x9B, 0.0f, 0);
    func_0018A3D0(s, ((K*)func_00164070(p))->f, -1.0f);
}
