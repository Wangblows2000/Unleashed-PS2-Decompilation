#include "common.h"
extern "C" void func_001ECCA0(void* p);
extern "C" f32 func_001EC4E0(f32 f);
extern "C" void func_001ECF70(void* p, f32 f);
extern "C" void func_001EEE00(void* p, f32 f);
extern "C" void func_001ED0F0(void* p, f32 f);
extern "C" void func_001ED9D0(void* p, f32 f);
extern u16 D_00873330;
extern "C" void func_001EC990(void* self, f32 f) {
    func_001ECCA0(self);
    if (D_00873330 == 0) {
        func_001ECF70(self, func_001EC4E0(f));
        func_001EEE00(self, func_001EC4E0(f));
    }
    func_001ED0F0(self, func_001EC4E0(f));
    if (D_00873330 == 0) func_001ED9D0(self, f);
}
