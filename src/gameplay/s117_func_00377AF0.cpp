#include "common.h"
class UnkVirt_00377AF0 { public:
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
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
};
extern "C" void func_001F94C0(void* self);
class CVector { public: char pad[0xC]; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
struct Str16 { char b[16]; };
extern "C" UnkVirt_00377AF0* func_00170A40();
extern "C" f32 func_0017F480(void* h);
extern "C" void func_001873A0(void* h, f32 a, f32 b);
extern "C" void func_001699C0(void* s, void* v);
extern "C" void func_00170A50(void* s, void* v, int z, f32 a, f32 b, f32 c, f32 d);
extern "C" void func_001733F0(void* s);
extern "C" int func_00182E50(void* h);
extern "C" int func_001856C0(void* h, int id);
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_0016E580(void* h, void* s);
extern "C" void func_000D2760(void* s, int f);
extern "C" void* D_00871B64;
extern "C" void* D_00871B68;
extern "C" f32 D_00871B6C;
extern "C" void CPlayerSpeedPosture3DVerticalAir_Update(void* self) {
    Str16 s, t;
    UnkVirt_00377AF0* h = func_00170A40();
    func_001873A0(h, func_0017F480(h), 0.0f);
    CVector v;
    func_001699C0(self, &v);
    func_00170A50(self, &v, 0, D_00871B6C, 360.0f, 0.0f, func_0017F480(h));
    func_001733F0(self);
    if (func_00182E50(h)) {
        func_000DCC90(&s, D_00871B64);
        func_0016E580(h, &s);
        func_000D2760(&s, -1);
        h->v48();
    }
    if (!func_001856C0(h, 0x23)) {
        func_000DCC90(&t, D_00871B68);
        func_0016E580(h, &t);
        func_000D2760(&t, -1);
        h->v48();
    }
}
/* CPlayerSpeedPosture3DVerticalAir_Update was func_00377AF0 (address 0x00377AF0); evidence: analysis/naming/names.csv */
