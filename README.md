# Waveshare Servo Wizard (CLI)

Minimal terminal-based discovery tool for ST (SMS_STS) and CF servos on
Linux/Raspberry Pi. It uses the existing SDK's shared SCSerial / SCS::Ping()
implementation. It does not modify any servo settings or command motion.

## Build

Install CMake, a C++ compiler and libgpiod development headers/library
compatible with the SDK (the supplied header uses the legacy gpiod_line API).

Place the SDK headers and SCS.cpp / SCSerial.cpp in the sdk/ directory,
or provide the paths separately:

    cmake -S . -B build -DSDK_INCLUDE_DIR=/path/to/sdk/include -DSDK_SOURCE_DIR=/path/to/sdk/src
    cmake --build build -j

If you already have a compiled SDK instead:

    cmake -S . -B build -DSDK_INCLUDE_DIR=/path/to/sdk/include -DSDK_LIBRARY=/path/to/libSCServo.a
    cmake --build build -j

Only headers were supplied with this request; SDK implementation files or a
compatible compiled library must be provided separately.

## Run

    ./build/waveshare_wizard /dev/ttyAMA0 <tx_enable_gpio> <rx_enable_gpio>

Replace the GPIO placeholders with your actual SDK GPIO line numbers.
The serial device and GPIO lines need to be accessible and not in use by
another process.

Commands: scan, help, exit (or quit).

The scan probes IDs 0 through 253 at each of the eight baudrates defined
in SMS_STS.h and CF.h: 1000000, 500000, 250000, 128000, 115200, 76800,
57600 and 38400. Failed port openings are reported and skipped;
the SDK/platform must support the requested rate, including 128000 and 76800.
A responding servo is reported immediately by ID and baudrate. Discovery does
not differentiate ST from CF: ping is common to both families. The scan uses
the SDK's default I/O timeout; a complete scan may take a while.
