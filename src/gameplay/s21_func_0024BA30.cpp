#include "common.h"
extern "C" void func_003F96B0(void* p);
struct S24BA30 { char pad[0x387]; u8 f387; char p1[0x1EC]; char* f574; };
extern "C" void func_0024BA30(S24BA30* s) {
    if (s->f387) {
        if (s->f574) {
            for (int i = 0; i < 2; i++) {
                func_003F96B0(s->f574 + i * 0x10A0);
            }
        }
    }
}
