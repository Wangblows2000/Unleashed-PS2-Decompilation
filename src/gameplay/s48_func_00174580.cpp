#include "common.h"
struct V { char b[16]; };
class UnkVirt_00174580 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();  virtual void v48(); };
extern "C" UnkVirt_00174580* func_00170A40();
extern "C" f32 func_0017F480(void*);
extern "C" void func_001873A0(void*, f32, f32);
extern "C" void* func_00164090(void*);
extern "C" void func_00161D50(void*, void*);
extern "C" void func_0018B3C0(void*);
extern "C" void func_001733F0(void*);
extern "C" s32 func_00182E50(void*);
extern "C" s32 func_001856C0(void*, s32);
extern "C" void func_000DCC90(V*, void*);
extern "C" void func_0016E580(void*, V*);
extern "C" void func_000D2760(V*, s32);
extern f32 D_008700EC, D_00870B18;
extern void* D_00870B00;
extern void* D_00870AFC;
extern "C" void func_00174580(char* self) {
    UnkVirt_00174580* p = func_00170A40();
    func_001873A0(p, func_0017F480(p), D_008700EC * D_00870B18);
    func_00161D50(self + 0x5C, func_00164090(self));
    func_0018B3C0(p);
    func_001733F0(self);
    if (func_00182E50(p) == 0) {
        if (func_001856C0(p, 0x23) != 0) {
            V a;
            func_000DCC90(&a, D_00870B00);
            func_0016E580(p, &a);
            func_000D2760(&a, -1);
            p->v48();
        } else {
            V b;
            func_000DCC90(&b, D_00870AFC);
            func_0016E580(p, &b);
            func_000D2760(&b, -1);
            p->v48();
        }
    }
}
