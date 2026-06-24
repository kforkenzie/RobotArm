#ifndef XBOX_H
#define XBOX_H

#include <stdbool.h>

typedef struct 
{
    float left_x;
    float left_y;
    float right_x;
    float right_y;
    // smoothening
    float left_x_prev;
    float left_y_prev;
    float right_x_prev;
    float right_y_prev;

    float left_trigger;
    float right_trigger;
    // smoothening
    float left_trigger_prev;
    float right_trigger_prev;
    bool a;
    bool b;
    bool x;
    bool y;

    
} xboxstate;

bool xbox_init(void);
bool xbox_update(xboxstate * state);
void xbox_shutdown(void);

#endif