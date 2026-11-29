#include "common.h"
struct Blk { char b[0x100]; };
struct Mtx { char b[0x40]; };
extern "C" void func_001FA0A0(Mtx* m);
struct Obj {
    char pad0a[0x220];
    Blk* ptr0[0x80];
    Blk blk0[0x80];
    Mtx mtx0[0x80];
    u16 cnt0;
    u16 cap0;
    Blk* ptr1[0x10];
    char pad1b[0xC];
    Blk blk1[0x10];
    Mtx mtx1[0x10];
    u16 cnt1;
    u16 cap1;
    Blk* ptr2[0x10];
    char pad2b[0xC];
    Blk blk2[0x10];
    Mtx mtx2[0x10];
    u16 cnt2;
    u16 cap2;
    Blk* ptr3[0x10];
    char pad3b[0xC];
    Blk blk3[0x10];
    Mtx mtx3[0x10];
    u16 cnt3;
    u16 cap3;
    Blk* ptr4[0x8];
    char pad4b[0xC];
    Blk blk4[0x8];
    Mtx mtx4[0x8];
    u16 cnt4;
    u16 cap4;
    Blk* ptr5[0x8];
    char pad5b[0xC];
    Blk blk5[0x8];
    Mtx mtx5[0x8];
    u16 cnt5;
    u16 cap5;
    Blk* ptr6[0x8];
    char pad6b[0xC];
    Blk blk6[0x8];
    Mtx mtx6[0x8];
    u16 cnt6;
    u16 cap6;
};
extern "C" void func_0041CA20(Obj* o) {
    int i;
    for (i = 0; i < 0x80; i++) {
        o->ptr0[i] = &o->blk0[i];
        func_001FA0A0(&o->mtx0[i]);
    }
    o->cnt0 = 0;
    o->cap0 = 0x80;
    for (i = 0; i < 0x10; i++) {
        o->ptr1[i] = &o->blk1[i];
        func_001FA0A0(&o->mtx1[i]);
    }
    o->cnt1 = 0;
    o->cap1 = 0x10;
    for (i = 0; i < 0x10; i++) {
        o->ptr2[i] = &o->blk2[i];
        func_001FA0A0(&o->mtx2[i]);
    }
    o->cnt2 = 0;
    o->cap2 = 0x10;
    for (i = 0; i < 0x10; i++) {
        o->ptr3[i] = &o->blk3[i];
        func_001FA0A0(&o->mtx3[i]);
    }
    o->cnt3 = 0;
    o->cap3 = 0x10;
    for (i = 0; i < 0x8; i++) {
        o->ptr4[i] = &o->blk4[i];
        func_001FA0A0(&o->mtx4[i]);
    }
    o->cnt4 = 0;
    o->cap4 = 0x8;
    for (i = 0; i < 0x8; i++) {
        o->ptr5[i] = &o->blk5[i];
        func_001FA0A0(&o->mtx5[i]);
    }
    o->cnt5 = 0;
    o->cap5 = 0x8;
    for (i = 0; i < 0x8; i++) {
        o->ptr6[i] = &o->blk6[i];
        func_001FA0A0(&o->mtx6[i]);
    }
    o->cnt6 = 0;
    o->cap6 = 0x8;
}
