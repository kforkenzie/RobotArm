from machine import UART
import time

# USB serial (Pico USB CDC)
uart = UART(0, 115200)

# Robot state
axis = [0.0] * 5
arm = False
save = False
play = False

last_update = time.ticks_ms()

TIMEOUT_MS = 200


def clamp(v, mn, mx):
    return max(mn, min(mx, v))


def parse_line(line):
    """
    Expected format:
    a1 a2 a3 a4 a5 arm save play
    """

    global axis, arm, save, play, last_update

    try:
        parts = line.decode().strip().split()

        if len(parts) != 8:
            return

        a1 = float(parts[0])
        a2 = float(parts[1])
        a3 = float(parts[2])
        a4 = float(parts[3])
        a5 = float(parts[4])

        arm  = bool(int(parts[5]))
        save = bool(int(parts[6]))
        play = bool(int(parts[7]))

        axis[0] = clamp(a1, -1, 1)
        axis[1] = clamp(a2, -1, 1)
        axis[2] = clamp(a3, -1, 1)
        axis[3] = clamp(a4, -1, 1)
        axis[4] = clamp(a5, -1, 1)

        last_update = time.ticks_ms()

    except:
        pass


def failsafe():
    """Stop robot if PC disconnects"""
    global axis

    if time.ticks_diff(time.ticks_ms(), last_update) > TIMEOUT_MS:
        for i in range(5):
            axis[i] = 0.0


def motor_outputs():
    """
    Placeholder for stepper control.

    For now just prints values.
    Later we replace this with GPIO step pulses.
    """

    print(
        "AX:",
        axis,
        "ARM:", arm,
        "SAVE:", save,
        "PLAY:", play
    )


print("Robot Pico ready...")

while True:

    if uart.any():
        try:
            line = uart.readline()
            if line:
                parse_line(line)
        except:
            pass

    failsafe()
    motor_outputs()

    time.sleep(0.05)