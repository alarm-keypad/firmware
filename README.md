# Alarm keypad firmware

This is the project firmware for Arduino Pro Micro.
Entered keypad keys are sent through USB serial line.

You can find the PCB details on [its dedicated repository](https://github.com/alarm-keypad/pcb).

## Build with PlatformIO

Build the project and upload on the board:
```
platformio run -t upload
```

To connect to serial console, you can use picocom:
```
picocom -b 9600 --omap crlf /dev/ttyUSB0
```
or sometimes:
```
picocom -b 9600 --omap crlf /dev/ttyACM0
```
(use `CTRL+A-X` to exit).

From there you can send the following commands:
- `state:armed`,
- `state:disarmed`,
- `state:arming`,
- `state:pending`, when alarm is waiting to be deactivated.

You can also see the following events:
- `keypress:` followed by key value,
- `password:` password is submitted (triggered when a sequence of key presses
  is done).

## Keypad mapping

You can customize your keypad mapping from `keypad.ino` by editing the
following definitions:
- `keys`, an array of keys values as they appear on the keypad,
- `pin_rows` and `pin_columns`, the matrix pins as wired on Arduino.

You have two examples already present in the code:
- **Membrane matrix 4x4** (disabled),
- **Tru Components 4x4**, which is working as-is for 4x4 and 4x3 (without
  letters) configurations.

