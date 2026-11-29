#include "common.h"
class UnkVirt_002073D0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(s32 k);
};
extern "C" s32 D_0087F7B0[];
extern "C" char D_007C2DD0[];
extern "C" UnkVirt_002073D0* func_00164070(void* s);
extern "C" void* func_00189FC0(UnkVirt_002073D0* o);
extern "C" void func_001835F0(UnkVirt_002073D0* o, void* p);
extern "C" void func_001832D0(UnkVirt_002073D0* o, const char* s);
extern "C" f32 func_0017F480(UnkVirt_002073D0* o);
extern "C" s32 func_0027D9A0(void* m, f32 t);
extern "C" s32 func_0027DA70(void* m);
extern "C" void func_001897B0(UnkVirt_002073D0* o, s32 a);
extern "C" void func_00189AF0(UnkVirt_002073D0* o, s32 a, s32 b);
extern "C" void func_00189FD0(UnkVirt_002073D0* o, s32 a);
extern "C" void func_002073D0(char* s) {
    UnkVirt_002073D0* o = func_00164070(s);
    void* m = func_00189FC0(o);
    func_001835F0(o, s + 0x70);
    func_001832D0(o, D_007C2DD0);
    if (!func_0027D9A0(m, func_0017F480(o))) return;
    if (*(s32*)(s + 0x6C) == 0) {
        if (func_0027DA70(m)) {
            if (D_0087F7B0[0] == 0x28) o->v36(0x1D);
            func_001897B0(o, *(s32*)(s + 0x68));
        } else {
            func_00189FD0(o, *(s32*)(s + 0x68));
        }
    } else {
        if (func_0027DA70(m)) {
            if (D_0087F7B0[0] == 0x28) o->v36(0x13);
            func_00189AF0(o, *(s32*)(s + 0x68), *(s32*)(s + 0x6C));
        } else {
            func_00189FD0(o, *(s32*)(s + 0x68));
        }
    }
}
