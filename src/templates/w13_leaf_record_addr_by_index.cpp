// Family template: returns the address of +@N2@ in record (word at +@N1@) of an array of 0xC0-byte records pointed
// to by the word at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13RecC0 {
    u8 unk[0xC0];
};
extern "C" u8* func_@SELF@(u8* self) {
    return (*(W13RecC0**)(self + @N0@))[*(s32*)(self + @N1@)].unk + @N2@;
}
