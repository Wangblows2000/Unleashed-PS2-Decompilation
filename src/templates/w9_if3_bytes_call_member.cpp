// Family template: if bytes +@N0@ and +@N1@ are non-zero and byte +@N2@ == 1: func_@A0@(this->unk@N3@).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self) {
    if (self[@N0@] && self[@N1@] && self[@N2@] == 1) {
        func_@A0@(*(void**)(self + @N3@));
    }
}
