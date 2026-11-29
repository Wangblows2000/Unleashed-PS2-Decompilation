#include "common.h"
extern "C" void* func_000D6BE0(unsigned int);
extern "C" void func_000D6C10(void*);
extern "C" void func_0067EB10(void*, const void*, unsigned int);
template <class T> inline T* cp_0013EAE0(const T* f, const T* l, T* d) { func_0067EB10(d, f, l - f); return d + (l - f); }
extern "C" void* func_0013EAE0(char* old, unsigned int osz, unsigned int nsz) {
    if (old == 0) return func_000D6BE0(nsz);
    char* p = (char*)func_000D6BE0(nsz);
    if (nsz < osz) osz = nsz;
    cp_0013EAE0(old, old + osz, p);
    func_000D6C10(old);
    return p;
}
