#include <stdio.h>
#include <windows.h>
#include <Xinput.h>

#include "xbox.h"
#include "serial.h"

int main(void)
{
    xboxstate state = {0};
    Serial serial = {0};

    setvbuf(stdout, NULL, _IONBF, 0); // force instant printing

    if (!xbox_init())
    {
        printf("Xbox init failed\n");
        return 1;
    }

    if (!serial_open(&serial, "\\\\.\\COM5", 115200))
    {
        printf("Serial open failed\n");
        return 1;
    }

    printf("Running robot controller...\n");

    while (1)
    {
        // Always update controller (DO NOT gate loop)
        xbox_update(&state);

        float axis1 = state.left_x;
        float axis2 = state.left_y;
        float axis3 = state.right_x;
        float axis4 = state.right_y;

        float axis5 =
            state.right_trigger -
            state.left_trigger;

        char buffer[128];

        sprintf(buffer,
            "%.3f %.3f %.3f %.3f %.3f %d %d %d\n",
            axis1, axis2, axis3, axis4, axis5,
            state.a, state.x, state.y
        );

        serial_write(&serial, buffer);

        printf("TX: %.2f %.2f %.2f %.2f %.2f\n",
            axis1, axis2, axis3, axis4, axis5);

        if (GetAsyncKeyState(VK_ESCAPE))
            break;

        Sleep(10); // ~100Hz loop
    }

    serial_close(&serial);
    xbox_shutdown();

    return 0;
}