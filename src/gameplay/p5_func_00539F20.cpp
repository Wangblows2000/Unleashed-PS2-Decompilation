#include "common.h"
struct DtorChain_00539F20 {
    DtorChain_00539F20* next;
    void* dtor;
    void* object;
};
extern u8 D_008A4610[];
#define HEAD (*(DtorChain_00539F20**)D_008A4610)
extern "C" void func_00539F20(void) {
    DtorChain_00539F20* gdc;
    while ((gdc = HEAD) != 0) {
        HEAD = gdc->next;
        ((void (*)(void*, s32))gdc->dtor)(gdc->object, -1);
    }
}
