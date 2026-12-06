#include "common.h"
extern "C" void GimTriggerPlaneControlSonic_SendPathKeepRunMessage(char* s, int a, int f);
extern "C" void GimTriggerPlaneControlSonic_SendLightSpeedDash(char* s, int a, int f);
extern "C" void func_00419C70(char* s, int a) {
    switch (*(int*)(s + 0x1A4)) {
    case 0: GimTriggerPlaneControlSonic_SendPathKeepRunMessage(s, a, 0); break;
    case 1: GimTriggerPlaneControlSonic_SendLightSpeedDash(s, a, 0); break;
    }
}
