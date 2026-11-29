#include "common.h"
struct V { char b[16]; };
class UnkVirt_0018A480 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(s32);
};
extern "C" void* func_0016E820();
extern "C" s32 func_00100740(void*, void*);
extern "C" s32 func_0018D630(void*);
extern "C" void* func_001ED790(void*, s32, s32);
extern "C" s32 func_0037A6B0(void*);
extern "C" void func_000DCC90(V*, void*);
extern "C" void func_0016E760(void*, V*);
extern "C" void func_000D2760(V*, s32);
extern void* D_00870BB4;
extern void* D_00872F48;
extern "C" void func_0018A480(UnkVirt_0018A480* self, s32 flag) {
    void* g = *(void* volatile*)&D_00870BB4;
    if (func_00100740(func_0016E820(), g) != 0) {
        if (func_0018D630(self) != 0) self->v32();
        if (flag == 0) {
            if (func_0037A6B0(func_001ED790(D_00872F48, 0, 1)) != 0) self->v36(0x25);
        }
        V l;
        func_000DCC90(&l, D_00870BB4);
        func_0016E760(self, &l);
        func_000D2760(&l, -1);
        self->v24();
    }
}
