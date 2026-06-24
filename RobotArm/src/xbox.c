#include <stdio.h>
#include <windows.h>
#include <Xinput.h>
#include <math.h>

#include "xbox.h"

static float apply_deadzone(float value, float deadzone)
{
    if (value > -deadzone && value < deadzone)
    {
        return 0.0f;
    }

    return value;
}

static float smooth(float current, float previous, float alpha)
{
    return (alpha * current) +
           ((1.0f - alpha) * previous);
}

bool xbox_update(xboxstate *state)
{
    if (state == NULL)
    {
        return false;
    }

    /* Save previous values for smoothing */
    state->left_x_prev = state->left_x;
    state->left_y_prev = state->left_y;
    state->right_x_prev = state->right_x;
    state->right_y_prev = state->right_y;

    state->left_trigger_prev = state->left_trigger;
    state->right_trigger_prev = state->right_trigger;

    const float stick_alpha = 0.20f;
    const float trigger_alpha = 0.12f;

    XINPUT_STATE xstate;
    ZeroMemory(&xstate, sizeof(XINPUT_STATE));

    if (XInputGetState(0, &xstate) != ERROR_SUCCESS)
    {
        return false;
    }

    /* Read sticks */
    state->left_x =
        xstate.Gamepad.sThumbLX / 32768.0f;

    state->left_y =
        xstate.Gamepad.sThumbLY / 32768.0f;

    state->right_x =
        xstate.Gamepad.sThumbRX / 32768.0f;

    state->right_y =
        xstate.Gamepad.sThumbRY / 32768.0f;

    /* Apply deadzones */
    state->left_x =
        apply_deadzone(state->left_x, 0.05f);

    state->left_y =
        apply_deadzone(state->left_y, 0.05f);

    state->right_x =
        apply_deadzone(state->right_x, 0.05f);

    state->right_y =
        apply_deadzone(state->right_y, 0.05f);

    /* Smooth sticks */
    state->left_x =
        smooth(state->left_x,
               state->left_x_prev,
               stick_alpha);

    state->left_y =
        smooth(state->left_y,
               state->left_y_prev,
               stick_alpha);

    state->right_x =
        smooth(state->right_x,
               state->right_x_prev,
               stick_alpha);

    state->right_y =
        smooth(state->right_y,
               state->right_y_prev,
               stick_alpha);

    /* Read triggers */
    state->left_trigger =
        xstate.Gamepad.bLeftTrigger / 255.0f;

    state->right_trigger =
        xstate.Gamepad.bRightTrigger / 255.0f;

    /* Trigger deadzone */
    state->left_trigger =
        apply_deadzone(state->left_trigger, 0.02f);

    state->right_trigger =
        apply_deadzone(state->right_trigger, 0.02f);

    /* Smooth triggers */
    state->left_trigger =
        smooth(state->left_trigger,
               state->left_trigger_prev,
               trigger_alpha);

    state->right_trigger =
        smooth(state->right_trigger,
               state->right_trigger_prev,
               trigger_alpha);

    /* Buttons */
    state->a =
        (xstate.Gamepad.wButtons & XINPUT_GAMEPAD_A) != 0;

    state->b =
        (xstate.Gamepad.wButtons & XINPUT_GAMEPAD_B) != 0;

    state->x =
        (xstate.Gamepad.wButtons & XINPUT_GAMEPAD_X) != 0;

    state->y =
        (xstate.Gamepad.wButtons & XINPUT_GAMEPAD_Y) != 0;

    return true;
}

bool xbox_init(void)
{
    return true;
}

void xbox_shutdown(void)
{
    /* Nothing to clean up yet */
}