#include "common.h"
struct CO_000DCC90_000D2760 { char pad[0xC]; CO_000DCC90_000D2760(const char*); ~CO_000DCC90_000D2760(); };
typedef CO_000DCC90_000D2760 Str;
struct NameT { const char* s; };
class UnkVirt_00391E50_v { public: virtual void v0(); virtual const NameT& v1(); };
struct Node { char pad[0x18]; UnkVirt_00391E50_v* val; };
struct It { Node* p; It(Node* q) : p(q) {} };
struct S39 { char pad[0x38]; int map; Node hdr; };
class UnkVirt_00391E50 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35();
    virtual void v36(int);
};
extern "C" char D_007EF088[];
extern "C" NameT D_007A6000[];
extern "C" const char* D_007B1EC8[];
extern "C" int D_0087F7B0[];
extern "C" UnkVirt_00391E50* func_00164070(S39*);
extern "C" void func_001856E0(UnkVirt_00391E50*, int);
extern "C" It func_00176AD0(void*, const Str&);
extern "C" int func_00681890(const char*, const char*);
extern "C" u32 func_00391960(UnkVirt_00391E50_v**);
extern "C" void func_0016E2C0(UnkVirt_00391E50*, int);
extern "C" void func_00391A00(S39*);
extern "C" void func_00391E50(S39* s) {
    UnkVirt_00391E50* o = func_00164070(s);
    func_001856E0(o, 0x55);
    u32 r = 0;
    {
        Str key(D_007EF088);
        It it = func_00176AD0(&s->map, key);
        if (it.p != &s->hdr) {
            UnkVirt_00391E50_v* p = it.p->val;
            const NameT& n = p ? p->v1() : D_007A6000[0];
            if (func_00681890(n.s, D_007B1EC8[0]) == 0) r = func_00391960(&it.p->val);
        }
    }
    func_0016E2C0(o, r + 0xCF);
    int mode = D_0087F7B0[0];
    if (mode == 10 || mode == 0x16 || mode == 0x28) {
        if (r < 2) o->v36(0x35);
        else o->v36(0x34);
    } else {
        o->v36(r + 0x32);
    }
    func_00391A00(s);
}
