#include "serial.h"
#include <stdio.h>

bool serial_open(Serial *s, const char *port, int baud)
{
    s->handle = CreateFileA(
        port,
        GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        0,
        NULL
    );

    if (s->handle == INVALID_HANDLE_VALUE)
        return false;

    DCB dcb = {0};
    dcb.DCBlength = sizeof(dcb);

    GetCommState(s->handle, &dcb);

    dcb.BaudRate = baud;
    dcb.ByteSize = 8;
    dcb.StopBits = ONESTOPBIT;
    dcb.Parity   = NOPARITY;

    SetCommState(s->handle, &dcb);

    return true;
}

void serial_close(Serial *s)
{
    if (s->handle)
        CloseHandle(s->handle);
}

bool serial_write(Serial *s, const char *data)
{
    DWORD written;
    return WriteFile(s->handle, data, strlen(data), &written, NULL);
}