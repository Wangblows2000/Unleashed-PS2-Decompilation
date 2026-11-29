#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(const char* a);
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
struct TI { const char* name; };
class Holder {
public:
    virtual void v0();
    virtual const TI& type();
};
struct Node { char pad[0x18]; Holder* content; };
struct It { Node* n; It(const It& o) : n(o.n) {} };
extern "C" TI D_007A6000[];
extern "C" TI D_007AE870[];
extern "C" char D_007B7320[];
extern "C" char D_007B7340[];
extern "C" u32 D_00870F44;
extern "C" void* func_00164070(void* s);
extern "C" s32 func_001E47D0(void* o);
extern "C" void func_0016E760(void* o, CO_000DCC90_000D2760* t);
extern "C" It func_00176AD0(void* m, const CO_000DCC90_000D2760& k);
extern "C" bool func_00176A80(Holder** a);
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" void func_001856D0(void* o, s32 n);
extern "C" void func_001776D0(void* s);
static inline void notify(void* o) {
    CO_000DCC90_000D2760 t(D_00870F44);
    func_0016E760(o, &t);
}
static inline void get(char* self, const CO_000DCC90_000D2760& key, bool& out) {
    It it(func_00176AD0(self + 0x38, key));
    if (it.n != (Node*)(self + 0x3C)) {
        const TI& ti = it.n->content ? it.n->content->type() : D_007A6000[0];
        if (func_00681890(ti.name, D_007AE870[0].name) == 0) out = func_00176A80(&it.n->content);
    }
}
extern "C" void func_001B6470(char* self) {
    void* o = func_00164070(self);
    if (func_001E47D0(o)) {
        CO_000DCC90_000D2760 t(D_00870F44);
        func_0016E760(o, &t);
        return;
    }
    self[0x68] = 0;
    self[0x69] = 0;
    self[0x6A] = 0;
    self[0x6B] = 0;
    *(s32*)(self + 0x6C) = 0;
    bool x = false;
    get(self, D_007B7320, x);
    if (x) func_001856D0(o, 0x40);
    get(self, D_007B7340, *(bool*)(self + 0x6B));
    func_001776D0(self);
}
