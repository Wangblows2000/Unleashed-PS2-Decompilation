#include "common.h"
extern "C" void func_004552C0(void* p);
extern "C" void func_004557E0(void* p);
extern "C" void func_004558D0(void* p);
extern "C" void OptionMenu_ApplyVibrationSelection(void* p);
extern "C" void func_00455CA0(void* p);
extern "C" void func_00455D10(void* p);
extern "C" void func_00453F30(char* self) {
    switch (*(unsigned*)(self + 0x174)) {
    case 0: func_004552C0(self); break;
    case 1: func_004557E0(self); break;
    case 2: func_004558D0(self); break;
    case 3: OptionMenu_ApplyVibrationSelection(self); break;
    case 4: func_00455CA0(self); break;
    case 5: func_00455D10(self); break;
    case 6: OptionMenu_ApplyVibrationSelection(self); break;
    }
}
