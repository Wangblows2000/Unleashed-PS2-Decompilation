#include "common.h"
struct P8DD990 {
    void func_008DDA90();
    void func_008DDB00();
    void func_008DDBC0();
    void func_008DDC00();
};
extern "C" void func_008DE0A0(P8DD990* self);
extern "C" void func_008DDEC0(P8DD990* self);
extern "C" void func_008DD990(P8DD990* self) {
    void (P8DD990::*tbl[4])() = { &P8DD990::func_008DDA90, &P8DD990::func_008DDB00, &P8DD990::func_008DDBC0,
                                  &P8DD990::func_008DDC00 };
    (self->*tbl[*((u8*)self + 0x201)])();
    func_008DE0A0(self);
    func_008DDEC0(self);
}
