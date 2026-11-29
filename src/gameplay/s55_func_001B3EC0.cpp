#include "common.h"
class UnkVirt_001B3EC0 { public: char pad[0x10]; };
extern "C" void* func_00164070(void);
extern "C" void func_002D6320(void* a, s32 b);
extern "C" void func_001DC4E0(void* a, s32 b);
extern "C" void func_000DCC90(void* a, s32 b);
extern "C" void func_0016E5A0(void* a, void* b);
extern "C" void func_000D2760(void* a, s32 b);
extern "C" void func_00188E80(void* a, s32 b);
extern "C" s32 func_00191D50(void* a, s32 b);
extern "C" void func_00191D70(void* a);
extern "C" void func_00176E00(void* a);
extern s32 D_00870EF0;
extern s32 D_008731C8;
class V { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
 virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
 virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
 virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
 virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(s32 a); };
extern "C" void func_001B3EC0(void* self) {
    V* o = (V*)func_00164070();
    func_002D6320((u8*)o + 0x3FC, 0xC);
    func_001DC4E0(o, 0);
    char tmp[16];
    func_000DCC90(tmp, D_00870EF0);
    func_0016E5A0(o, tmp);
    func_000D2760(tmp, -1);
    func_00188E80(o, D_008731C8);
    o->v43(4);
    if (func_00191D50(o, 0xF)) func_00191D70(o);
    func_00176E00(self);
}
