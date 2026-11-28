#include "common.h"
extern "C" void func_0039C140(void* p, int k);
extern "C" void func_0037F0F0(char* self, int k) {
    *(f32*)(self + 0xAFC) = 0.5f;
    *(s32*)(self + 0xA44) = 1;
    func_0039C140(*(void**)(self + 0x594), 5);
    switch (k) {
    case 9: func_0039C140(*(void**)(self + 0x594), 6); break;
    case 0xC: *(s32*)(self + 0xA44) = 0; break;
    case 0xB: *(s32*)(self + 0xA44) = 0; break;
    }
}
