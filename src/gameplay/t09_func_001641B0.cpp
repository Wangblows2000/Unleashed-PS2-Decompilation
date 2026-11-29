#include "common.h"
class CO_000DCC90_000D2760 { public: char pad[0x10]; CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
struct VT { void (*mgr)(void* src, void* dst, s32 op); };
struct Fn {
    VT* vt; char buf[0x1C];
    bool empty() const { return !vt; }
    Fn(const Fn& o) {
        vt = 0;
        if (!o.empty()) {
            vt = o.vt;
            o.vt->mgr((void*)o.buf, buf, 0);
        }
    }
    ~Fn() {
        if (vt) {
            if (vt->mgr) vt->mgr(buf, buf, 1);
            vt = 0;
        }
    }
};
struct Item { const char* name; Fn f; };
extern "C" void func_00166160(void* p);
extern "C" void func_00161CB0(void* s, const CO_000DCC90_000D2760& n, Fn f);
extern "C" void func_001641B0(char* s, Item** list) {
    func_00166160(s + 4);
    for (s32 i = 0; list[i]->name; i++) {
        func_00161CB0(s, CO_000DCC90_000D2760(list[i]->name), list[i]->f);
    }
}
