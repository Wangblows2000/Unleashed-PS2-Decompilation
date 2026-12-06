#include "common.h"
struct G { char p[0xC]; void* f; };
extern G* D_0077F760[];
extern char D_007B1F90[];
extern "C" void func_00193BA0(void*);
extern "C" void func_0067D008(void*, void*);
extern "C" void func_0067B560();
extern "C" void func_00192810(void*, unsigned, int);
extern "C" void* Bitset128_ConstructWithBit(void* self, unsigned n) {
    func_00193BA0(self);
    if (n >= 0x80) {
        func_0067D008(D_0077F760[0]->f, D_007B1F90);
        func_0067B560();
    }
    func_00192810(self, n, 1);
    return self;
}
/* Bitset128_ConstructWithBit was func_001FE960 (address 0x001FE960); evidence: analysis/naming/names.csv */
