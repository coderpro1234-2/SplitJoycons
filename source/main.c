// Modified from SplitJoycons by @xick (GPL-3.0): adds swapping of players 1 and 2.
#include <stdio.h>
#include <switch.h>

static const char* sideOf(HidNpadIdType id)
{
    u32 type = hidGetNpadDeviceType(id);
    if (type & HidDeviceTypeBits_JoyLeft)  return "LEFT (-)";
    if (type & HidDeviceTypeBits_JoyRight) return "RIGHT (+)";
    return "---";
}

int main(int argc, char* argv[])
{
    consoleInit(NULL);
    padConfigureInput(8, HidNpadStyleSet_NpadStandard);

    // Sideways mode, one Joy-Con per player
    hidSetNpadJoyHoldType(HidNpadJoyHoldType_Horizontal);
    hidSetNpadJoyAssignmentModeSingle(HidNpadIdType_No1, HidNpadJoyDeviceType_Left);
    hidSetNpadJoyAssignmentModeSingle(HidNpadIdType_No2, HidNpadJoyDeviceType_Right);

    // Listen to every controller, so either Joy-Con can swap
    PadState pad;
    padInitializeAny(&pad);

    printf("\x1b[1;1HSplitJoycons by @xick (swap mod)");
    printf("\x1b[3;1H1. Detach both Joy-Cons.");
    printf("\x1b[4;1H2. Press ZL or ZR to swap players.");
    printf("\x1b[5;1H3. Press HOME and return to your game.");

    while (appletMainLoop())
    {
        padUpdate(&pad);
        u64 kDown = padGetButtonsDown(&pad);

        if (kDown & HidNpadButton_Plus)
            break;

        if (kDown & (HidNpadButton_ZL | HidNpadButton_ZR))
            hidSwapNpadAssignment(HidNpadIdType_No1, HidNpadIdType_No2);

        printf("\x1b[7;1HPlayer 1: %-12s", sideOf(HidNpadIdType_No1));
        printf("\x1b[8;1HPlayer 2: %-12s", sideOf(HidNpadIdType_No2));
        consoleUpdate(NULL);
    }

    consoleExit(NULL);
    return 0;
}
