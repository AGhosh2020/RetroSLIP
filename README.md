# RetroSLIP

**Hayes-compatible SLIP dialer for DOS**

RetroSLIP is a lightweight SLIP dialer for DOS designed to work with Hayes-compatible serial modems.

It provides modem initialization, dialing, optional login/password handling, SLIP connection setup, and modem hang-up functionality.

## Version

**Current version: v1.1.0**

RetroSLIP v1.1.0 adds selectable modem dialing methods while maintaining
backward compatibility with existing configurations.

### What's new in v1.1.0

- Added **tone dialing** using `ATDT`.
- Added **pulse dialing** using `ATDP`.
- Tone dialing remains the default.
- Existing RetroSLIP commands remain compatible with v1.00 configurations.

### Current v1.1.0 Screenshot

The following screenshot shows the current **RetroSLIP v1.1.0** command-line
interface and usage information:

![RetroSLIP v1.1.0 current version](docs/screenshots/rslip-current-version.png)

The screenshot documents the current v1.1.0 usage display, including `/H` and
`/HANGUP`. Existing v1.00 commands remain compatible with v1.1.0.



## Features

- Hayes-compatible modem dialing
- SLIP connection support
- Serial COM1–COM4 support
- UART-based serial communication
- Supports standard UART baud rates from 300 to 115200 bps
- `56000` bps input is accepted and internally mapped to the standard UART rate of `57600` bps
- Optional username and password login
- Modem hang-up using `/H` or `/HANGUP`
- All command-line options are case-insensitive
- Designed for DOS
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

Additional compatibility testing was successfully performed using:

- **IBM AT Model 5170**
- **Intel 80286**
- **IBM PC DOS 3.00**
- **86Box**
- **512 KB RAM**
- **COM1 at 1200 bps**
- **86Box Standard Hayes-compatible Modem**
- **SLIP mode**
- SLIPPER
- mTCP

An 8250 UART is supported by the program but has **not been tested on a real IBM PC**.

## Usage

```text
RSLIP COM1|COM2|COM3|COM4|1|2|3|4 baud phone [user] [password] [OPTION]

RSLIP COM1|COM2|COM3|COM4|1|2|3|4 [baud] /H

RSLIP COM1|COM2|COM3|COM4|1|2|3|4 [baud] /HANGUP
```

### Arguments

| Argument | Description |
|---|---|
| `COMx` / `1\|2\|3\|4` | Serial port, COM1 through COM4 |
| `baud` | UART baud rate (300–115200; `56000` maps to `57600`); required for normal dialing, optional for `/H` and `/HANGUP` |
| `phone` | Telephone number to dial |
| `user` | Optional login username |
| `password` | Optional login password |
| `/TONE` | Use tone dialing (`ATDT`); default |
| `/PULSE` | Use pulse dialing (`ATDP`) |
| `/H` | Hang up an active modem connection |
| `/HANGUP` | Hang up an active modem connection |
| `OPTION` | `/TONE`, `/PULSE`, `/H`, or `/HANGUP`; options are case-insensitive |

### Examples

```text
RSLIP COM1 2400 5551234
RSLIP 1 2400 5551234
RSLIP COM2 9600 5551234 user password
RSLIP 2 9600 5551234 user password
RSLIP COM3 28800 18005551234
RSLIP 3 28800 18005551234
RSLIP COM1 1200 5551234 /TONE
RSLIP COM1 1200 5551234 /PULSE
RSLIP COM2 56000 0000
RSLIP COM2 /H
RSLIP 2 /HANGUP
RSLIP COM2 56000 /H
RSLIP 2 56000 /HANGUP
```

All options are **case-insensitive**.

### Baud-rate note

`56000` bps is accepted as a convenient input value and internally uses the standard UART rate of `57600` bps.

For example:

```text
RSLIP COM2 56000 0000
```

will configure the UART for `57600` bps.

## Hang-up command compatibility

The hang-up commands accept the baud rate optionally:

```text
RSLIP COM2 /H
RSLIP COM2 /HANGUP
```

The older form with a baud rate remains supported for compatibility:

```text
RSLIP COM2 28800 /H
RSLIP COM2 28800 /HANGUP
```

For normal dialing, the baud rate remains required.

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

Before reconnecting, run either:

```text
RSLIP COMx /H
```

or:

```text
RSLIP COMx /HANGUP
```

The baud rate is optional for hang-up commands. If a baud rate is supplied,
RetroSLIP uses it; otherwise, the current UART baud rate is used.

`/H` and `/HANGUP` are case-insensitive, and the baud rate is optional
when using either hang-up option.

For example:

```text
RSLIP COM2 /H
```

or:

```text
RSLIP COM2 /HANGUP
```

The older form with an explicit baud rate remains supported:

```text
RSLIP COM2 28800 /H
RSLIP COM2 28800 /HANGUP
```

In most cases, this will successfully disconnect the modem and allow you to reconnect normally.

If the modem does not disconnect or the system remains in an unusable state, a **hard reset may be required**.

## Using RetroSLIP with SLIPPER and mTCP

RetroSLIP can be used together with the **SLIPPER** SLIP driver and **mTCP**.

> **Note:** The configuration below is an example for **86Box's SLIRP networking with its Standard Hayes-compatible Modem on a serial COM port**. It is not intended to imply that the exact 86Box serial-modem settings apply to every real modem or serial setup.

### Example configuration

> **86Box-specific dial-up number:** `0000` and `0.0.0.0` are the default
> dial-up numbers used by the **86Box Standard Hayes-compatible Modem / SLIRP
> test environment**. They are specific to 86Box testing and are **not**
> RetroSLIP default telephone numbers. When using a real modem or another
> environment, replace them with the appropriate telephone number.

RetroSLIP:

Default tone dialing:

```text
RSLIP COM2 56000 0000
```

Explicit tone dialing:

```text
RSLIP COM2 56000 0000 /TONE
```

Pulse dialing:

```text
RSLIP COM2 56000 0000 /PULSE
```

The existing command without `/TONE` or `/PULSE` remains valid and uses
tone dialing (`ATDT`) by default.

or:

```text
RSLIP COM2 56000 0.0.0.0
```

SLIPPER:

```text
SLIPPER COM2 VEC=60 BAUD=56000 ETHER
```

mTCP environment:

```text
SET MTCPCFG=D:\PROGRAMS\MTCP\MTCP.CFG
SET MTCPSLIP=true
```

**Example `MTCP.CFG` used with this configuration:**

```text
PACKETINT 0x60
IPADDR 10.0.2.15
NETMASK 255.255.255.0
GATEWAY 10.0.2.2
NAMESERVER 8.8.8.8
```

The `ETHER` option is used because mTCP expects an Ethernet-style network interface.

### 1200 bps IBM AT / PC DOS 3.00 example

The following configuration was successfully tested in **86Box** using an emulated **IBM AT Model 5170 (Intel 80286)** running **IBM PC DOS 3.00**, with **512 KB RAM** and **COM1 at 1200 bps**.

The 86Box network configuration used:

```text
Network mode: SLIRP
Adapter: Standard Hayes-compatible Modem
Serial port: COM1
Baud rate: 1200
```

This is specifically an **86Box serial-modem configuration**.

RetroSLIP:

Default tone dialing:

```text
RSLIP COM1 1200 <phone-number>
```

Explicit tone dialing:

```text
RSLIP COM1 1200 <phone-number> /TONE
```

Pulse dialing:

```text
RSLIP COM1 1200 <phone-number> /PULSE
```

The original command remains valid in v1.1.0 because tone dialing is still
the default.

SLIPPER:

```text
SLIPPER COM1 VEC=60 BAUD=1200 ETHER
```

**`MTCP.CFG` used in this 1200 bps test:**

```text
PACKETINT 0x60
IPADDR 10.0.2.15
NETMASK 255.255.255.0
GATEWAY 10.0.2.2
NAMESERVER 8.8.8.8
```

mTCP environment:

```text
SET MTCPCFG=D:\PROGRAMS\MTCP\MTCP.CFG
SET MTCPSLIP=true
```

The 1200-bps test successfully established the SLIP connection and allowed mTCP networking applications to run, including **mTCP PING** and **mTCP TELNET**.

At **1200 bps**, communication is very slow. Lower baud rates provide less serial throughput, so network operations take longer and applications with relatively short network timeouts may time out before a response arrives. This is expected behavior at low serial speeds.

## Web Browser Testing

RetroSLIP has also been tested with DOS web browsers through the
**RetroSLIP → SLIPPER → mTCP** networking stack.

### Arachne

**Arachne Web Browser** was successfully tested with:

```text
MS-DOS 6.22
86Box
Intel 486 Socket 3
ASUS PVI-486SP3
Hayes-compatible modem
COM1
RetroSLIP
SLIPPER
mTCP
ProtoWeb proxy
```

Arachne successfully established network connectivity and loaded web pages.
No issue was observed with **RetroSLIP, SLIPPER, or mTCP** during this test.

#### Arachne configuration screenshots

The following screenshots document the Arachne configuration used during testing,
including the dialer, serial-port, modem, login, proxy, and mTCP/WATTCP settings.

**Arachne Dialer Setup — serial port, phone number, modem initialization, and
dialing method**

![Arachne Dialer Setup](docs/screenshots/arachne-dialer-setup.png)

**Arachne Dialer Setup — modem initialization and login script settings**

![Arachne modem and login settings](docs/screenshots/arachne-modem-login-settings.png)

**Arachne Internet Settings — HTTP/FTP proxy configuration**

![Arachne Internet Settings](docs/screenshots/arachne-internet-settings.png)

**Arachne/WATTCP configuration — IP address and TCP/IP settings**

![Arachne WATTCP TCP/IP settings](docs/screenshots/arachne-wattcp-settings.png)

**86Box Standard Hayes-compatible Modem configuration used for the Arachne test**

This screenshot shows the **86Box Network settings and Standard Hayes-compatible
Modem configuration** used for the Arachne test, including **COM1** and **56000
bps**.

![86Box Standard Hayes-compatible Modem configuration for Arachne](docs/screenshots/arachne-86box-modem-settings.png)

**Arachne external dial-up / BOOTP configuration**

The Arachne **External dial-up driver setup** also provides a **"Try to do BOOTP"** option, which Arachne documents as working with **SLIPPER, CSLIPPER, and DOSPPPD**. When this option is selected, the manually entered IP address, gateway, and netmask fields are not necessarily used for the connection.

Therefore, values such as `0.0.0.0` visible in the Arachne TCP/IP configuration do not by themselves indicate that the network configuration is invalid. In this test setup, the external SLIP environment provides the network configuration. The serial-port and Hayes-compatible modem settings are handled by the external dial-up setup (RetroSLIP/SLIPPER and the 86Box modem configuration).

The screenshot above documents the **86Box Standard Hayes-compatible Modem configuration** used for the successful Arachne test.

### MicroWeb

**MicroWeb was tested with RetroSLIP over COM1 and was able to establish a
connection and load Win3x.org through the same RetroSLIP → SLIPPER → mTCP
networking stack.**

**MicroWeb successfully loading Win3x.org (COM1)**

![MicroWeb successfully loading Win3x.org over COM1](docs/screenshots/microweb-win3x-com1-working.png)

> ⚠️ **Known MicroWeb issue:** MicroWeb can fail while loading a page with a
> **"Divide overflow"** error. The failure has occurred even when RetroSLIP is
> using **COM1**, so this is **not a COM2-specific issue**. After the divide
> error, launching MicroWeb again may freeze the DOS system.
>
> ![MicroWeb Divide overflow](docs/screenshots/microweb-divide-overflow.png)
>
> The issue has occurred with **COM1 as well as COM2**. The exact cause has not
> yet been determined. It may be related to MicroWeb itself, its configuration,
> or an interaction between MicroWeb and the TCP/IP networking environment.
>
> This is currently documented as a **known MicroWeb issue**, not a confirmed
> RetroSLIP issue.
>
> MicroWeb: https://github.com/jhhoward/MicroWeb

### Software references

- **mTCP:** [https://www.brutman.com/mTCP/](https://www.brutman.com/mTCP/)
- **SLIPPER (SLIPPR15):** [Download the SLIPPER ZIP](https://dos.retropc.se/network/tcpip/general/slippr15.zip)
- **DOS TCP/IP networking archive:** [https://dos.retropc.se/network/tcpip/general/00_index.htm](https://dos.retropc.se/network/tcpip/general/00_index.htm)
- **MicroWeb:** [https://github.com/jhhoward/MicroWeb](https://github.com/jhhoward/MicroWeb)
- **Arachne for MS-DOS:** [https://archive.org/details/msdos_arachne](https://archive.org/details/msdos_arachne)
- **86Box:** [https://86box.net/](https://86box.net/)
- **86Box GitHub:** [https://github.com/86Box/86Box](https://github.com/86Box/86Box)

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

### Primary 486 test

The primary test environment is:

```text
86Box
MS-DOS 6.22
Intel 486 Socket 3
ASUS PVI-486SP3
16 MB RAM
COM2
28800 bps and 56000 bps input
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

### IBM AT Model 5170 / PC DOS 3.00 test

Additional testing was successfully performed in **86Box** using an emulated **IBM AT Model 5170 (Intel 80286)** running **IBM PC DOS 3.00**. The machine was configured with **512 KB RAM**, using **COM1 at 1200 bps**.

```text
86Box
IBM AT Model 5170
Intel 80286
IBM PC DOS 3.00
512 KB RAM
COM1
1200 bps
Hayes-compatible modem
16450 UART
SLIPPER
mTCP
TELNET
```

RetroSLIP successfully established the SLIP link at **1200 bps**. The test also successfully used **SLIPPER**, **mTCP PING**, and **mTCP TELNET** over the SLIP connection.

#### 86Box IBM AT / PC DOS 3.00 screenshots

The following screenshots document the **86Box IBM AT Model 5170** test configuration.

> **Version note:** Some existing screenshots may show **RetroSLIP v1.00**.
> The commands shown in those screenshots remain valid in **v1.1.0**.
> v1.1.0 keeps the existing tone-dialing behavior (`ATDT`) as the default;
> `/TONE` makes that behavior explicit, while `/PULSE` selects pulse dialing.

**IBM AT Model 5170 / PC DOS 3.00 / 512 KB RAM**

![86Box IBM AT Model 5170 machine settings](docs/screenshots/ibm-at-5170-machine-settings.png)

**86Box SLIRP network adapter using a COM1 Hayes-compatible modem**

![86Box SLIRP network settings](docs/screenshots/ibm-at-5170-slip-network-settings.png)

**COM1 configured for 1200 bps**

![86Box Hayes-compatible modem configuration at 1200 bps](docs/screenshots/ibm-at-5170-modem-1200bps-settings.png)

The DOS-side test screenshots are also included:

![RetroSLIP running on IBM AT Model 5170 with IBM PC DOS 3.00 at 1200 bps](docs/screenshots/ibm-at-pc-dos-3-1200-retroslip.png)

![mTCP networking over the 1200 bps SLIP connection](docs/screenshots/ibm-at-pc-dos-3-1200-mtcp-telnet.png)

**mTCP TELNET connected to `bbs.protoweb.org`**

![mTCP TELNET connected to bbs.protoweb.org](docs/screenshots/ibm-at-pc-dos-3-1200-mtcp-bbs.png)


## Baud-Rate Testing

The following baud rates have been tested successfully:

- **1,200 bps** — tested on an emulated IBM AT Model 5170 / Intel 80286 running IBM PC DOS 3.00 in 86Box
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
- Real IBM PC or IBM-compatible hardware has not been tested.
- 8250 UART support is present but has not been tested on real hardware.
- Testing includes a 16550-compatible UART with FIFO enabled in the primary 486 test and an 16450 UART in the IBM AT Model 5170 test.
- Only a Hayes-compatible modem setup has been tested.
- Other DOS versions have not been extensively tested.
- **IBM PC DOS 3.00 has been tested; other PC DOS versions have not been extensively tested.**
- **DR-DOS and FreeDOS have not been extensively tested.**
- Other DOS emulators have not been tested.
- Other SLIP drivers have not been tested.
- Other DOS TCP/IP applications have not been extensively tested.
- Real physical Hayes-compatible serial modems have not been tested.
- Username/password dial-up SLIP authentication has not been tested.
- Real physical serial modems and dial-up connections have not been tested.
- Not every supported baud rate has been individually tested.
- Behavior may vary depending on the UART, modem, emulator, serial configuration, and DOS environment.

## Compatibility

RetroSLIP should be considered **experimental retrocomputing software**.

It was developed primarily for:

```text
MS-DOS 6.22
IBM PC DOS 3.00
86Box
Intel 486 / Intel 80286
Hayes-compatible serial modems
SLIPPER
mTCP
```

Compatibility with other configurations may vary.

## Dialing Methods

RetroSLIP supports the following dialing methods. The dialing options are **case-insensitive**:

- **Tone dialing** — `ATDT` (default)
- **Pulse dialing** — `ATDP`

Examples:

```text
RSLIP COM1 1200 5551234
RSLIP COM1 1200 5551234 /TONE
RSLIP COM1 1200 5551234 /PULSE
```

If no dialing method is specified, RetroSLIP uses tone dialing (`ATDT`).

> **Note:** Tone & Pulse dialing has not been tested with a real physical modem or telephone line.

## Demo

The demonstration video was recorded using **RetroSLIP v1.00**.

The same demonstration remains applicable to **RetroSLIP v1.1.0** because
the existing dialing behavior is unchanged when no dialing method option
is specified. Tone dialing (`ATDT`) remains the default.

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

The existing 486 Socket 3 demonstration remains part of the project documentation.

> **Note:** The demonstration was recorded with RetroSLIP v1.00.
> It remains valid for RetroSLIP v1.1.0 because tone dialing (`ATDT`) is
> still the default. The video does not demonstrate the new `/PULSE` option.


## Why RetroSLIP?

The project was originally created because existing SLIP dialing tools did not work correctly with the author's particular **86Box + MS-DOS 6.22** setup.

Rather than relying on an existing dialer, RetroSLIP was written specifically for this environment.

The project also serves as a modern recreation of the classic DOS dial-up networking experience.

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
