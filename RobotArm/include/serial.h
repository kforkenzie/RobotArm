#ifndef SERIAL_H
#define SERIAL_H

#include <windows.h>
#include <stdbool.h>

typedef struct
{
    HANDLE handle;
} Serial;

bool serial_open(Serial *s, const char *port, int baud);
void serial_close(Serial *s);
bool serial_write(Serial *s, const char *data);

#endif