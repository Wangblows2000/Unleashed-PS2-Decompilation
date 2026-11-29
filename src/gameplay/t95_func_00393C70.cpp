#include "common.h"
extern "C" void func_000DCC90(void* s, const char* c);
extern "C" void func_000D2760(void* s, s32 f);
struct Str { u32 flag; u32 pad; char* p; Str(const char* c) { func_000DCC90(this, c); } ~Str() { func_000D2760(this, -1); } };
struct TI { const char* name; };
class Holder { public: virtual void v0(); virtual const TI& type(); };
struct Node { char pad[0x18]; Holder* h; };
struct It { Node* n; It(const It& o) : n(o.n) {} };
class UnkVirt_00393C70 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(s32 n);
};
struct S { char pad[0x38]; char map[4]; char end[0x34]; u8 b70; char p71[3]; f32 f74; };
extern "C" const char* D_00871BBC;
extern "C" char D_007EF3C0[];
extern "C" TI D_007A6000[];
extern "C" TI D_007AD688[];
extern "C" UnkVirt_00393C70* func_00164070();
extern "C" s32 func_001856C0(void* p, s32 n);
extern "C" void func_001E3FE0(void* p);
extern "C" void func_0016E760(void* p, const Str& s);
extern "C" It func_00176AD0(void* m, const Str& k);
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" f32 func_001B4CA0(Holder** h);
extern "C" void func_00185C70(void* p, f32 f);
extern "C" void func_001E3FA0(void* p);
extern "C" void func_0018D3E0(void* p, s32 n);
extern "C" void func_00176D50(S* s);
extern "C" void func_00393C70(S* s) {
    UnkVirt_00393C70* p = func_00164070();
    f32 v;
    if (!func_001856C0(p, 0x57)) {
        func_001E3FE0(p);
        Str t(D_00871BBC);
        func_0016E760(p, t);
    }
    {
        Str key(D_007EF3C0);
        It it = func_00176AD0(s->map, key);
        if (it.n != (Node*)s->end) {
            if (func_00681890((it.n->h ? it.n->h->type() : D_007A6000[0]).name, D_007AD688[0].name) == 0) {
                v = func_001B4CA0(&it.n->h);
            }
        }
    }
    func_00185C70(p, -1.0f);
    s->b70 = 1;
    if (v < 0.0f) s->f74 = -1.0f;
    else s->f74 = 0.3f;
    func_001E3FA0(p);
    func_0018D3E0(p, 0);
    p->v36(0x10);
    func_00176D50(s);
}
