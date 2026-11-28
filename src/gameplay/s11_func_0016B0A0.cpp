#include "common.h"
class G { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void* v7(); };
class UnkVirt_0016B0A0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void* v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(void* a, void* b); };
extern "C" void* func_0016C030();
extern "C" s32 func_0016EEE0(void* p);
extern "C" void func_000D9510(void* p);
extern "C" void func_001EF3E0(void* p);
extern G* D_00872CAC;
struct O { UnkVirt_0016B0A0 base; };
extern "C" void func_0016B0A0(char* self) {
    if (func_0016EEE0(func_0016C030()) == 0) {
        if (*(u8*)(self + 0x128) == 0) {
            func_000D9510(D_00872CAC->v7());
            func_001EF3E0(self);
            void* r = ((UnkVirt_0016B0A0*)self)->v33();
            ((UnkVirt_0016B0A0*)self)->v37(self + 0x80, r);
            *(u8*)(self + 0x128) = 1;
        }
    }
}
