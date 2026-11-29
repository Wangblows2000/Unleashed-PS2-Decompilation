#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() { func_001F94C0(this); } C_0084A2C0(const C_0084A2C0&); virtual ~C_0084A2C0() {} };
class UnkVirt_0018B8D0 { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual int v45();
};
struct V16 { int a, b, c; };
extern "C" void* D_00870BD8;
extern "C" void* D_00870BC8;
extern "C" void* D_00870BC4;
extern "C" void func_00178790(void*, int, int);
extern "C" void func_000DCC90(V16*, void*);
extern "C" void func_000D2760(V16*, int);
extern "C" void func_0016E5F0(void*, V16*);
extern "C" void func_0016E760(void*, V16*);
extern "C" void func_0016E560(void*, V16*);
extern "C" C_0084A2C0 func_00189010(void*);
extern "C" C_0084A2C0 func_0016FF70(const C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016DE60(void*);
extern "C" bool func_0018F820(void*, int*, C_0084A2C0*, C_0084A2C0*, const C_0084A2C0&);
extern "C" void func_0018BC10(void*, void*, void*);
extern "C" void func_0018BAB0(void*, int);
inline void upd(char* s, const C_0084A2C0& v) { func_000DB420(s + 0x290, v); }
extern "C" void func_0018B8D0(UnkVirt_0018B8D0* self, int a, void* b, void* c) {
    if (self->v45() == 0) return;
    char* s = (char*)self;
    func_00178790(*(void**)(s + 0x37C), 0x1E, 1);
    { V16 t1; func_000DCC90(&t1, D_00870BD8); func_0016E5F0(self, &t1); func_000D2760(&t1, -1); }
    self->v5();
    upd(s, func_0016FF70(func_00189010(self)));
    if (*(u8*)(s + 0x284) != 0) { V16 t2; func_000DCC90(&t2, D_00870BC4); func_0016E760(self, &t2); func_000D2760(&t2, -1); }
    { V16 t3; func_000DCC90(&t3, D_00870BC8); func_0016E560(self, &t3); func_000D2760(&t3, -1); }
    if (a != 0) {
        func_0018BC10(self, b, c);
    } else {
        int x;
        C_0084A2C0 p;
        C_0084A2C0 q;
        if (func_0018F820(self, &x, &p, &q, func_0016DE60(self))) {
            func_0018BC10(self, &p, &q);
        } else {
            func_0018BAB0(self, 0);
        }
    }
}
