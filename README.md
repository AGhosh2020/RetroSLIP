# RetroSLIP

**Hayes-compatible SLIP dialer for MS-DOS**

RetroSLIP is a lightweight SLIP dialer for MS-DOS designed to work with Hayes-compatible serial modems.

It provides modem initialization, dialing, optional login/password handling, SLIP connection setup, and modem hang-up functionality.

## Features

- Hayes-compatible modem dialing
- SLIP connection support
- Serial COM1–COM4 support
- UART-based serial communication
- Supports standard UART baud rates from 300 to 115200 bps
- `56000` bps input is accepted and internally mapped to the standard UART rate of `57600` bps
- Optional username and password login
- Modem hang-up using `/H` or `/HANGUP`
- Designed for MS-DOS
- Compatible with the SLIPPER SLIP driver and mTCP networking stack

## Project Status

RetroSLIP was compiled with **Borland Turbo C 2.01** and tested primarily in:

- **MS-DOS 6.22**
- **86Box**
- **Intel 486 Socket 3**
- **ASUS PVI-486SP3**
- **16 MB RAM**
- Hayes-compatible modem
- 16550-compatible UART with FIFO enabled
- SLIPPER
- mTCP

An 8250 UART is supported by the program but has **not been tested on a real IBM PC**.

## Usage

```text
RSLIP COM1|COM2|COM3|COM4 baud phone [user] [password]

RSLIP COM1|COM2|COM3|COM4 baud /H

RSLIP COM1|COM2|COM3|COM4 baud /HANGUP
```

### Arguments

| Argument | Description |
|---|---|
| `COMx` | Serial port, COM1 through COM4 |
| `baud` | UART baud rate |
| `phone` | Telephone number to dial |
| `user` | Optional login username |
| `password` | Optional login password |
| `/H` | Hang up an active modem connection |
| `/HANGUP` | Hang up an active modem connection |

### Examples

```text
RSLIP COM1 2400 5551234
RSLIP COM2 9600 5551234 user password
RSLIP COM3 28800 18005551234
RSLIP COM2 56000 5551234
RSLIP COM2 56000 /H
RSLIP COM4 115200 /HANGUP
```

### Baud-rate note

`56000` bps is accepted as a convenient input value and internally uses the standard UART rate of `57600` bps.

For example:

```text
RSLIP COM2 56000 5551234
```

will configure the UART for `57600` bps.

## WARNING

**Do NOT select a COM port used by a serial mouse or another serial device, such as a serial printer, serial terminal, or other serial peripheral.**

Doing so may cause **device malfunction or strange behavior**.

Make sure the selected COM port is connected to the intended Hayes-compatible modem.

## Possible AT-command Failure

If RetroSLIP reports:

```text
No response to AT command.
```

possible causes include:

- Wrong COM port
- Device is not a Hayes-compatible modem
- Modem is already connected and in data mode
- Another program or driver is using the COM port
- The selected COM port belongs to another serial device

## Disconnecting After Ctrl+Alt+Del

If **Ctrl+Alt+Del** is pressed while a modem connection is active, the modem may remain connected.

Before reconnecting, run:

```text
RSLIP COMx baud /H
```

or:

```text
RSLIP COMx baud /HANGUP
```

For example:

```text
RSLIP COM2 28800 /H
```

or:

```text
RSLIP COM2 28800 /HANGUP
```

In most cases, this will successfully disconnect the modem and allow you to reconnect normally.

If the modem does not disconnect or the system remains in an unusable state, a **hard reset may be required**.

## Using RetroSLIP with SLIPPER and mTCP

RetroSLIP can be used together with the **SLIPPER** SLIP driver and **mTCP**.

Example:

```text
RSLIP COM2 56000 5551234
```

A typical SLIPPER configuration may look like:

```text
SLIPPER COM2 VEC=60 BAUD=56000 ETHER
```

The `ETHER` option is used because mTCP expects an Ethernet-style network interface.

Example mTCP configuration:

```text
SET MTCPCFG=D:\PROGRAMS\MTCP\MTCP.CFG
SET MTCPSLIP=true
```

RetroSLIP itself does not provide the TCP/IP stack. Networking is handled by software such as SLIPPER and mTCP.

## Build Instructions

RetroSLIP was compiled using **Borland Turbo C 2.01**.

The source is intended to be compiled in a DOS/Turbo C 2.01 environment.

From the Turbo C 2.01 DOS environment, run:

```text
TCC RSLIP.C
```

This produces:

```text
RSLIP.EXE
```

## Important Source-File Compatibility Note

`RSLIP.C` was developed for the Turbo C 2.01 environment.

If `RSLIP.C` is opened and saved using a modern editor such as:

- Visual Studio Code
- Notepad++
- Windows Notepad
- another modern text editor

Turbo C 2.01 may fail to compile the file because of differences in text-file formatting or encoding.

If this happens:

1. Open `RSLIP.C` using the DOS `EDIT` editor.
2. Save the file again.
3. Open it in Turbo C 2.01.
4. Compile normally:

```text
TCC RSLIP.C
```

## Tested Configuration

The primary test environment is:

```text
86Box
MS-DOS 6.22
Intel 486 Socket 3
ASUS PVI-486SP3
16 MB RAM
Hayes-compatible modem
16550-compatible UART
FIFO enabled
SLIPPER
mTCP
```

Testing has included:

- Hayes modem dialing
- SLIP connection establishment
- SLIPPER
- mTCP networking
- Successful ping

## Baud-Rate Testing

The following baud rates have been tested successfully:

- **28,800 bps**
- **56,000 bps input**, internally using **57,600 bps**

Other standard UART baud rates are supported by the program, including:

```text
300
1200
2400
4800
9600
19200
28800
38400
56000
57600
115200
```

However, not every supported baud rate has been individually tested.

Additional testing on different hardware, UARTs, modems, and baud rates is welcome.

## Known Limitations

- Testing has primarily been performed on **MS-DOS 6.22**.
- Testing has primarily been performed in **86Box**.
- Real IBM PC hardware has not been tested.
- 8250 UART support is present but has not been tested on real hardware.
- Testing has been performed with a 16550-compatible UART with FIFO enabled.
- Only a Hayes-compatible modem setup has been tested.
- Other DOS versions have not been extensively tested.
- PC DOS, DR-DOS, and FreeDOS have not been extensively tested.
- Other DOS emulators have not been tested.
- Other SLIP drivers have not been tested.
- Other DOS TCP/IP applications have not been extensively tested.
- Real physical Hayes-compatible serial modems have not been tested.
- Not every supported baud rate has been individually tested.
- Behavior may vary depending on the UART, modem, emulator, serial configuration, and DOS environment.

## Compatibility

RetroSLIP should be considered **experimental retrocomputing software**.

It was developed primarily for:

```text
MS-DOS 6.22
86Box
Hayes-compatible serial modems
SLIPPER
mTCP
```

Compatibility with other configurations may vary.

## Demo

A demonstration video shows RetroSLIP running on:

**486 Socket 3 / MS-DOS 6.22 / 86Box**

The demonstration covers:

- Hayes-compatible modem dialing
- SLIP connection establishment
- SLIPPER
- mTCP networking
- Successful network connectivity

**YouTube Demo:**

https://www.youtube.com/watch?v=zzhTUORcnJM

## Why RetroSLIP?

The project was originally created because existing SLIP dialing tools did not work correctly with the author's particular **86Box + MS-DOS 6.22** setup.

Rather than relying on an existing dialer, RetroSLIP was written specifically for this environment.

The project also serves as a modern recreation of the classic MS-DOS dial-up networking experience.

## Development

RetroSLIP was developed with assistance from AI.

AI suggestions were used during development, but the code was also manually debugged, tested, modified, and corrected during development.

## License

Copyright (C) 2026 **Aniruddha Ghosh**

Licensed under the **GNU General Public License v3.0**.

See the `LICENSE` file for details.

## Author

**Aniruddha Ghosh**

GitHub:

https://github.com/AGhosh2020

## Retro computing nostalgia

The project was inspired in part by the author's childhood experience with dial-up Internet around **2005–2007**, and by the desire to recreate dial-up networking using an MS-DOS environment many years later.

Feedback, testing reports, bug reports, and compatibility information are welcome.
