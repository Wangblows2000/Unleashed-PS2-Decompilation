#include "common.h"
struct Mgr_00161CB0 { void (*manage)(void* in, void* out, int op); };
struct Fn_00161CB0 {
    Mgr_00161CB0* mgr;
    char stor[4];
    bool empty() const { return !mgr; }
    void clear() {
        if (mgr) {
            if (mgr->manage) mgr->manage(stor, stor, 1);
            mgr = 0;
        }
    }
    void assign(Fn_00161CB0& f) {
        if (&f != this) {
            clear();
            if (!f.empty()) {
                mgr = f.mgr;
                f.mgr->manage(f.stor, stor, 0);
            }
        }
    }
};
extern "C" char* func_00165A60(void*, void*);
extern "C" void func_00161CB0(char* self, void* key, Fn_00161CB0* f) {
    ((Fn_00161CB0*)(func_00165A60(self + 4, key) + 0xC))->assign(*f);
}
