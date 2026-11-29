#include "common.h"
class Cnt { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SP {
    void* p; Cnt* volatile c;
    SP() {}
    SP(const SP& o) : p(o.p) { Cnt* t = o.c; c = t; if (t) ++c->use; }
    ~SP() { Cnt* s = c; if (s) { if (--s->use == 0) { s->dispose(); if (--s->weak == 0) s->destroy(); } } }
};
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
class UnkVirt_001E4880 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36(s32 n);
};
extern "C" u32 D_00871070;
extern "C" f32 D_00872F28;
extern "C" char D_007BDD00[];
extern "C" s32 func_001856C0(void* o, s32 n);
extern "C" SP func_001E8FE0(const s32& n);
extern "C" void func_0010BD30(void*, char*, int, void*, f32, SP);
extern "C" void func_001E4610(void* o);
extern "C" void func_0016E760(void* o, CO_000DCC90_000D2760* t);
extern "C" s32 func_00167510(void* p, s32* id, f32* v, s32 n);
extern "C" f32 func_00167660(s32 id);
extern "C" void func_0018FDB0(void* o, f32 v);
static inline void notify(char* self) {
    CO_000DCC90_000D2760 t(D_00871070);
    func_0016E760(self, &t);
}
extern "C" void func_001E4880(char* self, s32 flag) {
    s32 n;
    s32 id;
    f32 v;
    if (flag) {
        void* p = func_001856C0(self, 0x36) ? *(void**)(self + 0x1080) : 0;
        if (p) {
            n = 3;
            SP sp = func_001E8FE0(n);
            func_0010BD30(*(char**)(self + 0xD0) + 0x20, D_007BDD00, 0x1D06, p, 0.0f, sp);
        }
        func_001E4610(self);
        notify(self);
    } else {
        ((UnkVirt_001E4880*)self)->v36(0x23);
        func_0018FDB0(self, func_00167510(*(void**)(self + 0x114), &id, &v, 0x70) ? v * func_00167660(id) : D_00872F28);
    }
}
