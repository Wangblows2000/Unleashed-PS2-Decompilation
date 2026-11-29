#include "common.h"
class CO_000DCC90_000D2760 { public: char b[0xC]; CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
typedef CO_000DCC90_000D2760 Str;
struct Name { const char* s; };
class Holder { public: virtual void v0(); virtual const Name& v1(); };
struct Node { u8 pad[0x18]; Holder* h; };
struct It { Node* p; };
struct O { u8 p0[0x38]; u8 map[4]; u8 hdr[0x78 - 0x3C]; u8 b78; u8 b79; };
extern "C" {
extern char D_007EAD38[];
extern Name D_007A6000[];
extern const char* D_007AE870[];
void* func_00164070();
s32 func_001856C0(void* p, s32 n);
s32 func_00681890(const char* a, const char* b);
u8 func_00176A80(Holder** h);
void func_0016E2C0(void* p, s32 id);
void func_00360DC0(O* o);
}
extern "C" void func_00176AD0(It* r, void* map, const Str& k);
static inline const Name& GetName(Node* n) {
    if (n->h) return n->h->v1();
    return D_007A6000[0];
}
extern "C" void func_00360940(O* o) {
    void* p = func_00164070();
    if (func_001856C0(p, 0x20)) return;
    o->b79 = 0;
    {
        It it;
        Str k(D_007EAD38);
        func_00176AD0(&it, o->map, k);
        if (it.p != (Node*)o->hdr) {
            if (func_00681890(GetName(it.p).s, D_007AE870[0]) == 0) {
                o->b79 = func_00176A80(&it.p->h);
            }
        }
    }
    if (o->b79) func_0016E2C0(p, 0x87);
    else func_0016E2C0(p, 0x84);
    func_00360DC0(o);
    o->b78 = 0;
}
