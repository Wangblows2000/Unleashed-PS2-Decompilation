#include "common.h"
class CO_000DCC90_000D2760 {
public:
    u32 w0;
    u32 w4;
    char* p8;
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
};
typedef CO_000DCC90_000D2760 Str;
struct FnVt { void (*manage)(const void*, void*, int); };
struct Fn {
    FnVt* vt;
    char st[0x10];
    bool empty() const { return !vt; }
    Fn(const Fn& f) : vt(0) {
        if (!f.empty()) {
            vt = f.vt;
            f.vt->manage(f.st, st, 0);
        }
    }
    ~Fn() {
        if (vt) {
            if (vt->manage) vt->manage(st, st, 1);
            vt = 0;
        }
    }
};
struct E1642A0 { const char* name; Fn fn; };
struct Node1642A0 { Node1642A0* prev; Node1642A0* next; E1642A0* val; };
struct It1642A0 {
    Node1642A0* n;
    It1642A0(Node1642A0* p) : n(p) {}
    It1642A0(const It1642A0& o) : n(o.n) {}
    bool operator!=(const It1642A0& o) const { return n != o.n; }
    void operator++() { n = n->next; }
};
struct List1642A0 { s32 size; Node1642A0 sent; };
extern "C" void func_00166160(void* p);
extern "C" void func_00161CB0(void* self, const Str& s, const Fn& f);
extern "C" void func_001642A0(char* self, List1642A0* l) {
    func_00166160(self + 4);
    if (l->size != 0) {
        It1642A0 it(l->sent.next);
        It1642A0 end(&l->sent);
        for (; it != end; ++it) {
            if (it.n->val->name) {
                Str s(it.n->val->name);
                Fn f(it.n->val->fn);
                func_00161CB0(self, s, f);
            }
        }
    }
}
