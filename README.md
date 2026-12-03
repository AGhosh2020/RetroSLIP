# RetroSLIP

**Hayes-compatible SLIP dialer for DOS**

RetroSLIP is a lightweight SLIP dialer for DOS designed to work with Hayes-compatible serial modems. It handles modem initialization, dialing, optional username/password login, SLIP connection setup, and modem hang-up.

## Version

**Current version: v3.0.0**

RetroSLIP v3.0.0 is a compatibility-first SLIP dialer. It uses a BIOS INT 14h serial backend by default, offers an optional DIRECT UART backend for high-speed operation, and supports interactive **username/password login** for servers that request it.

### Highlights

- **Username/password login, only if the server asks.** After `CONNECT`, RetroSLIP waits for the remote `login:` / `username:` prompt, asks for your username, then waits for a `password:` prompt and asks for your password. The password is echoed as `*`. If the server shows no login prompt, RetroSLIP does not ask for credentials and connects normally.
- **Login result detection.** RetroSLIP waits for the server's `SLIP SESSION STARTING` message. If it does not arrive, or the server rejects the login, RetroSLIP reports the failure and hangs up.
- **Credentials are entered at prompts**, not on the command line (see [Usage](#usage)).
- **BIOS backend by default**, reading the COM-port I/O address from the BIOS Data Area, so no traditional COM1/COM2 addresses are assumed.
- **DIRECT UART backend:** `RSLIP /DIRECT=xxxx baud phone`, with the address as the **first** argument and no COM port needed.
- **`/BIOS`** to select the BIOS backend explicitly, and **`/INFO`** to list the COM ports and I/O addresses recorded in the BIOS Data Area.
- **`/H` / `/HANGUP`** work in both modes: `RSLIP COMx /H` and `RSLIP /DIRECT=xxxx /H`.
- **Startup banner** shows the version, copyright and build date/time.
- **SLIPPER stays usable after a hang-up and reconnect.** The UART interrupt state is saved and restored, so SLIPPER can remain resident across `/H` and a new RetroSLIP connection.
- Tested with **tone** and **pulse** dialing, and on five emulated machines (see [v3.0.0 Compatibility Testing](#v300-compatibility-testing)).

## Video Demos

**RetroSLIP v3.0.0 demo:**

https://www.youtube.com/watch?v=QAvFiuxxlU0

The demo shows RetroSLIP running in 86Box with a Hayes-compatible modem, SLIPPER, mTCP, and DOS Internet access.

## Command-Line Screenshots

### v3.0.0 in use

The v3.0.0 banner, backend line and dial mode are visible in the test screenshots below, for example the BIOS backend on the IBM PC AT:

![RetroSLIP v3.0.0 on the IBM PC AT, BIOS backend](docs/screenshots/v3.0.0/at5170-rslip-v3-bios-9600.png)

and the DIRECT UART backend on the 486:

![RetroSLIP v3.0.0 on the 486, DIRECT UART backend](docs/screenshots/v3.0.0/486-rslip-v3-direct-uart.png)

## Features

- Hayes-compatible modem dialing, tone or pulse
- SLIP connection support
- **Interactive username/password login** with masked password entry
- **BIOS INT 14h serial backend** using the BIOS Data Area for COM-port discovery
- Optional **DIRECT UART backend** with an explicitly supplied I/O base
- BIOS serial rates from 110 to 9600 bps
- High-speed DIRECT UART rates up to 115200 bps
- `56000` bps input accepted and internally mapped to `57600` bps
- Modem hang-up using `/H` or `/HANGUP`
- `/INFO` COM-port report from the BIOS Data Area
- Case-insensitive command-line options
- Designed for DOS and older PC-compatible systems
- Compatible with the **SLIPPER** SLIP driver, **EtherSLIP**, and the **mTCP** networking stack

## Usage

```text
RSLIP COMx baud phone [OPTION]
RSLIP /DIRECT=xxxx baud phone [OPTION]
RSLIP COMx /H
RSLIP /DIRECT=xxxx /H
RSLIP /INFO
```

### Arguments

| Argument | Description |
|---|---|
| `COMx` / `1\|2\|3\|4` | Serial port number, used in BIOS mode |
| `baud` | BIOS: 110 to 9600; DIRECT: rates up to 115200; `56000` maps to `57600` |
| `phone` | Telephone number to dial |
| `/TONE` | Tone dialing (`ATDT`); default |
| `/PULSE` | Pulse dialing (`ATDP`) |
| `/BIOS` | Use the BIOS backend explicitly |
| `/DIRECT=xxxx` | DIRECT UART mode at the hexadecimal I/O base `xxxx`; must be the first argument |
| `/UART=xxxx` | Alias for `/DIRECT=xxxx` |
| `/H` | Hang up an active modem connection; **no baud rate is accepted** |
| `/HANGUP` | Alias for `/H` |
| `/INFO` | Show BIOS COM-port numbers and I/O addresses |

### Username and password

Credentials are **not** passed on the command line in v3.0.0, and they are **only requested if the server asks for them**. After the modem connects, RetroSLIP prompts as follows when the server presents a login:

```text
CONNECT
Waiting for login prompt...
86Box SLIP Server
login:
Username: <typed by you>
Username sent.
Waiting for password prompt...
Password: ******
Password sent.
SLIP session starting
Server accepted the login.
SLIP link established.
```

Each prompt times out after 60 seconds of no input, in which case RetroSLIP hangs up and exits.

**Servers that do not ask for a login** work without a username or password. If no `login:` / `username:` prompt appears, RetroSLIP prints a note and goes straight to the SLIP link:

```text
CONNECT
Waiting for login prompt...
No login prompt; credentials were not requested.
SLIP link established.
```

Likewise, if the server asks for a username but never shows a `password:` prompt, RetroSLIP sends only the username and reports `No password prompt; password was not requested.`

RetroSLIP waits up to about 15 seconds for each of the `login:` and `username:` prompts before deciding the server does not use a login, so a connection to a server with no login can take a little longer to start.

### Examples

BIOS mode:

```text
RSLIP COM1 2400 5551234
RSLIP COM2 9600 5551234
RSLIP COM1 9600 5551234 /TONE
RSLIP COM1 1200 5551234 /PULSE
RSLIP COM2 /H
RSLIP COM2 /HANGUP
```

High-speed DIRECT mode:

```text
RSLIP /DIRECT=03F8 57600 5551234
RSLIP /DIRECT=03F8 56000 5551234
RSLIP /UART=02F8 57600 5551234
RSLIP /DIRECT=03F8 115200 5551234 /TONE
RSLIP /DIRECT=03F8 /H
```

`/DIRECT=xxxx` and `/UART=xxxx` require the actual UART I/O base. DIRECT mode does not assume a COM-port address.

## Hang-up

The hang-up command does not require a baud rate:

```text
RSLIP COM1 /H
RSLIP COM2 /HANGUP
RSLIP /DIRECT=02F8 /H
```

A command such as `RSLIP COM2 28800 /H` is **not valid**. After hang-up, RetroSLIP reports the modem result and confirms that the connection was terminated.

If **Ctrl+Alt+Del** is pressed while a modem connection is active, the modem may remain connected. Run `/H` or `/HANGUP` before reconnecting.

You can leave SLIPPER loaded, run `/H`, and reconnect with RetroSLIP without restarting SLIPPER.

## Using RetroSLIP with SLIPPER and mTCP

RetroSLIP can be used with the **SLIPPER** SLIP driver and **mTCP**.

The same mTCP configuration is used on every test machine. This keeps the tests focused on the DOS machine, UART, modem and packet-driver layer.

### Common mTCP configuration

Environment variables:

```text
SET MTCPCFG=D:\PROGRAMS\MTCP\MTCP.CFG
SET MTCPSLIP=true
```

`MTCP.CFG`:

```text
PACKETINT 0x60
IPADDR 10.0.2.15
NETMASK 255.255.255.0
GATEWAY 10.0.2.2
NAMESERVER 8.8.8.8
```

SLIPPER is started on the same COM port and speed that RetroSLIP used, for example:

```text
SLIPPER COM2 VEC=60H BAUD=56000 ETHER
SLIPPER COM1 VEC=60H BAUD=9600 ETHER
```

For the 86Box SLIRP modem test environment, `0000` / `0.0.0.0` are used as the dial-up test values. These are specific to the 86Box test environment and are not RetroSLIP default telephone numbers.

## v3.0.0 Compatibility Testing

All v3.0.0 tests were run in **86Box 7.0 (build 11298)**, using a Hayes-compatible modem on the SLIRP/SLIP network and the **username/password login** described below.

| Machine | CPU | DOS | Backend | Baud | SLIP driver | mTCP ping | MicroWeb | Telnet |
|---|---|---|---|---|---|---|---|---|
| Intel 486 (ASUS PVI-486SP3, 16 MB) | 486 @ 33 MHz | MS-DOS 6.22 | DIRECT UART `02F8` | 56000 input, 57600 UART | SLIPPER 1.5 | 4/4, about 52.9 ms | Not retested in v3.0.0 | ProtoWeb BBS works |
| Amstrad PC2086 | 8086 @ 8 MHz | MS-DOS 3.30A | BIOS, COM1 `03F8` | 9600 | SLIPPER 1.5 | 4/4, about 101.8 ms | **Works** (Wiby) | ProtoWeb BBS works |
| IBM PC AT Model 5170 | 80286 | PC DOS 3.00 | BIOS, COM1 `03F8` | 9600 | SLIPPER 1.5 | 4/4, about 101.8 ms | **Works** (Wiby, EGA mode) | ProtoWeb BBS works |
| IBM PC 5150 (1982) | 8088 | PC DOS 3.30 | BIOS | 1200 | SLIPPER 1.5 | 4/4, about 515.3 ms | **Fails**, see [MicroWeb issue](#the-microweb-issue) | ProtoWeb BBS works |
| IBM PCjr | 8088 | PC DOS 2.10 | BIOS, COM1 `02F8` | 2400 | EtherSLIP (`ETHERSL`) | 4/4, about 278.8 ms | **Black screen**, see [MicroWeb issue](#the-microweb-issue) | ProtoWeb BBS works |

Ping times are taken from the screenshots and vary with baud rate: the slower the serial link, the higher the latency.

### Intel 486 / MS-DOS 6.22 (DIRECT UART, 57600)

```text
RSLIP /UART:02F8 56000 0000
SLIPPER COM2 VEC=60H BAUD=56000 ETHER
```

RetroSLIP logs in with a username and password, then SLIPPER and mTCP work. `ping www.google.com` returns 4/4 replies, Arachne works, and mTCP TELNET connects to the ProtoWeb Synchronet BBS.

![486: RetroSLIP v3.0.0 DIRECT UART](docs/screenshots/v3.0.0/486-rslip-v3-direct-uart.png)

![486: login and SLIP link established](docs/screenshots/v3.0.0/486-rslip-v3-login-slip-established.png)

![486: SLIPPER at 56000 baud](docs/screenshots/v3.0.0/486-slipper-56000-ether.png)

![486: mTCP ping www.google.com](docs/screenshots/v3.0.0/486-mtcp-ping-google.png)

![486: Arachne desktop](docs/screenshots/v3.0.0/486-arachne-desktop.png)

![486: Arachne loading the ProtoWeb iNode gateway](docs/screenshots/v3.0.0/486-arachne-protoweb-inode.png)

![486: mTCP TELNET to the ProtoWeb BBS](docs/screenshots/v3.0.0/486-telnet-protoweb-bbs.png)

### Amstrad PC2086 / Intel 8086 @ 8 MHz (BIOS, 9600)

```text
RSLIP COM1 9600 0000
SLIPPER COM1 VEC=60H BAUD=9600 ETHER
```

![Amstrad PC2086: RetroSLIP v3.0.0 BIOS backend](docs/screenshots/v3.0.0/pc2086-rslip-v3-bios-9600.png)

![Amstrad PC2086: login and SLIP link established](docs/screenshots/v3.0.0/pc2086-rslip-v3-login-slip-established.png)

![Amstrad PC2086: SLIPPER at 9600 baud](docs/screenshots/v3.0.0/pc2086-slipper-9600-ether.png)

![Amstrad PC2086: mTCP ping google.com](docs/screenshots/v3.0.0/pc2086-mtcp-ping-google.png)

![Amstrad PC2086: MicroWeb loading Wiby](docs/screenshots/v3.0.0/pc2086-microweb-wiby.png)

![Amstrad PC2086: mTCP TELNET to the ProtoWeb BBS](docs/screenshots/v3.0.0/pc2086-telnet-protoweb-bbs.png)

### IBM PC AT Model 5170 / Intel 80286 (BIOS, 9600)

```text
RSLIP COM1 9600 0000
SLIPPER COM1 VEC=60H BAUD=9600 ETHER
```

![IBM PC AT: RetroSLIP v3.0.0 BIOS backend](docs/screenshots/v3.0.0/at5170-rslip-v3-bios-9600.png)

![IBM PC AT: login, SLIP link established and SLIPPER](docs/screenshots/v3.0.0/at5170-rslip-v3-login-slipper.png)

![IBM PC AT: mTCP ping google.com](docs/screenshots/v3.0.0/at5170-mtcp-ping-google.png)

![IBM PC AT: MicroWeb loading Wiby](docs/screenshots/v3.0.0/at5170-microweb-wiby.png)

![IBM PC AT: MicroWeb Wiby search results](docs/screenshots/v3.0.0/at5170-microweb-search.png)

![IBM PC AT: mTCP TELNET to the ProtoWeb BBS](docs/screenshots/v3.0.0/at5170-telnet-protoweb-bbs.png)

### IBM PC 5150 (1982) / Intel 8088 (BIOS, 1200)

The PC 5150 was tested at **1200 bps**, the slowest rate in this round. Login, SLIPPER, mTCP ping and TELNET all work; latency is about half a second per ping, as expected for 1200 bps.

![IBM PC 5150: 86Box modem settings at 1200 baud](docs/screenshots/v3.0.0/pc5150-86box-modem-login-config-1200.png)

![IBM PC 5150: login at 1200 baud](docs/screenshots/v3.0.0/pc5150-rslip-v3-login-1200.png)

![IBM PC 5150: mTCP ping google.com at 1200 baud](docs/screenshots/v3.0.0/pc5150-mtcp-ping-google-1200.png)

![IBM PC 5150: mTCP TELNET to the ProtoWeb BBS](docs/screenshots/v3.0.0/pc5150-telnet-protoweb-bbs.png)

MicroWeb on this machine is a separate, long-standing issue; see [The MicroWeb issue](#the-microweb-issue).

### IBM PCjr (BIOS, 2400, EtherSLIP)

The PCjr's serial-port mapping is unusual: with no internal modem, the rear RS-232 port is logically COM1 while the physical I/O base is `02F8h` / IRQ3. The BIOS backend reads the real address from the BIOS Data Area (`COM1: BIOS address 0x2F8`) instead of assuming the traditional PC mapping.

The PCjr test used **EtherSLIP** (`ETHERSL`) with mTCP at 2400 bps. mTCP ping completed 4/4 and TELNET to the ProtoWeb BBS works.

![IBM PCjr: RetroSLIP v3.0.0 BIOS backend at 2400 baud, COM1 at 0x2F8](docs/screenshots/v3.0.0/pcjr-rslip-v3-bios-2400.png)

![IBM PCjr: login and SLIP link established](docs/screenshots/v3.0.0/pcjr-rslip-v3-login-slip-established.png)

![IBM PCjr: EtherSLIP packet driver, I/O port 0x2F8, IRQ 3, 2400 baud](docs/screenshots/v3.0.0/pcjr-etherslip-driver-2400.png)

![IBM PCjr: mTCP ping google.com at 2400 baud](docs/screenshots/v3.0.0/pcjr-mtcp-ping-google-2400.png)

![IBM PCjr: mTCP TELNET to the ProtoWeb BBS](docs/screenshots/v3.0.0/pcjr-telnet-protoweb-bbs.png)

## Username and Password Dial-up (86Box)

Username and password dial-up login was **tested in 86Box**, using the 86Box SLIP server (the banner reads `86Box SLIP Server`). At the time of writing, this login support is available in **86Box experimental builds**; the screenshots were taken with 86Box 7.0 (build 11298).

How it was set up:

1. In 86Box, the network adapter is set to **SLIRP** with the **Standard Hayes-compatible Modem** and the username and password are entered in the modem's settings.
2. RetroSLIP dials, waits for `login:`, and sends the username you type.
3. RetroSLIP waits for `password:` and sends the password you type, echoing `*`.
4. RetroSLIP waits for `SLIP SESSION STARTING` and then reports `SLIP link established.`

![86Box modem settings with SLIP username and password (486)](docs/screenshots/v3.0.0/486-86box-modem-login-config.png)

![86Box modem settings with SLIP username and password (Amstrad PC2086)](docs/screenshots/v3.0.0/pc2086-86box-modem-login-config.png)

![Login sequence on the 486](docs/screenshots/v3.0.0/486-rslip-v3-login-slip-established.png)

![Login sequence on the Amstrad PC2086](docs/screenshots/v3.0.0/pc2086-rslip-v3-login-slip-established.png)

This login flow was tested on all five machines in the table above. Connecting without a username and password, to a server that does not request them, was also tested and works normally.

RetroSLIP currently matches the login prompts (`login:` / `username:` / `password:`) and the `SLIP SESSION STARTING` message used by the 86Box SLIP server. Other SLIP servers that use different prompts or wording have not been tested.

## Tone and Pulse Dialing

- **Tone dialing** (`/TONE`, the default) is shown in the screenshots (`Dial mode : TONE (ATDT)`).
- **Pulse dialing** (`/PULSE`, `ATDP`) was also tested in 86Box and works. No screenshot was taken for the pulse test.

## SLIPPER vs EtherSLIP

Both SLIPPER and EtherSLIP can provide a packet-driver interface for DOS networking, but in the current tests **EtherSLIP is noticeably slower than SLIPPER**.

- **SLIPPER** is the preferred packet driver when it works correctly on the target machine. It was used on the 486, Amstrad PC2086, IBM PC AT and IBM PC 5150 in the v3.0.0 round.
- **EtherSLIP** is a compatibility alternative and was used on the IBM PCjr in the v3.0.0 round.
- The difference is most noticeable in interactive applications such as DOS web browsers and TELNET.

This is a packet-driver performance observation from the current test environments, not a claim that every hardware or emulator configuration will behave the same.

## Web Browser Testing

RetroSLIP has been tested with DOS web browsers and TELNET through the RetroSLIP -> packet driver -> mTCP stack.

### Arachne

Arachne works on the 486 with RetroSLIP, SLIPPER and mTCP, including the ProtoWeb iNode gateway shown above.

### MicroWeb

**MicroWeb is a current open-source DOS web browser project designed to run on minimal/vintage hardware.** MicroWeb project: https://github.com/jhhoward/MicroWeb

Results are mixed across machines:

| Machine | MicroWeb result |
|---|---|
| Intel 486 | SLIPPER can produce **Divide overflow**; EtherSLIP can load FrogFind but may eventually freeze. Not retested in v3.0.0 |
| Amstrad PC2086 (8086 @ 8 MHz) | **Works**; Wiby loads |
| IBM PC AT Model 5170 | **Works**; Wiby loads and searches |
| IBM PC 5150 | **Fails** during/after video initialization with a black screen and/or Divide overflow; also reproduced without RetroSLIP/SLIPPER |
| IBM PCjr | **Black screen** after the video mode is chosen; the network itself works (ping and TELNET succeed) |

### The MicroWeb issue

MicroWeb prints `Network interface initialised`, then asks you to pick a video mode. On the **IBM PC 5150** and the **IBM PCjr**, choosing a mode leads to a **black screen** (and on the PC 5150 sometimes a **Divide overflow**). It is the same symptom on both machines.

This is **not currently considered a RetroSLIP or SLIPPER problem**:

- The same black screen / Divide overflow was reproduced on the PC 5150 when testing MicroWeb **without** RetroSLIP and SLIPPER running.
- On the PCjr, ping and TELNET work normally over the same RetroSLIP link; only MicroWeb's video initialization fails.

The exact cause has not been determined. It may involve MicroWeb, DOS, video-mode handling, or 86Box emulation.

**IBM PCjr, v3.0.0:** the network stack is up, MicroWeb offers the video modes, and after choosing a mode the screen goes black.

![IBM PCjr: MicroWeb video-mode selection](docs/screenshots/v3.0.0/pcjr-microweb-video-mode-select.png)

![IBM PCjr: MicroWeb black screen after choosing a video mode](docs/screenshots/v3.0.0/pcjr-microweb-black-screen.png)

## Software References

- **mTCP:** https://www.brutman.com/mTCP/
- **SLIPPER (SLIPPR15):** https://dos.retropc.se/network/tcpip/general/slippr15.zip
- **EtherSLIP:** https://github.com/mbbrutman/EtherSLIP
- **DOS TCP/IP networking archive:** https://dos.retropc.se/network/tcpip/general/00_index.htm
- **MicroWeb:** https://github.com/jhhoward/MicroWeb
- **Arachne for MS-DOS:** https://archive.org/details/msdos_arachne
- **86Box:** https://86box.net/
- **86Box GitHub:** https://github.com/86Box/86Box

RetroSLIP itself does not provide the TCP/IP stack. Networking is handled by software such as SLIPPER, EtherSLIP and mTCP.

## Build Instructions

RetroSLIP was compiled using **Borland Turbo C 2.01**.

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

If `RSLIP.C` is opened and saved using a modern editor, Turbo C 2.01 may fail to compile the file because of differences in text-file formatting or encoding.

If this happens:

1. Open `RSLIP.C` using the DOS `EDIT` editor.
2. Save the file again.
3. Open it in Turbo C 2.01.
4. Compile normally:

```text
TCC RSLIP.C
```

## Baud-Rate Testing

The following configurations have been tested successfully:

- **1200 bps**: IBM PC 5150, IBM PC AT Model 5170
- **2400 bps**: IBM PCjr
- **9600 bps**: IBM PC AT Model 5170, Amstrad PC2086, IBM PC 5150 and IBM PCjr
- **56,000 bps input -> 57,600 bps UART rate**: Intel 486, Amstrad PC2086

Other standard UART baud rates are supported by the program in DIRECT mode, including:

```text
300
1200
2400
4800
9600
14400
19200
28800
38400
56000
57600
115200
```

Not every supported baud rate has been individually tested.

## Project Status

RetroSLIP v3.0.0 was compiled with **Borland Turbo C 2.01** and tested in **86Box 7.0**.

Current compatibility testing includes:

- MS-DOS 6.22 on Intel 486
- Amstrad PC2086 / Intel 8086 @ 8 MHz
- IBM PC AT Model 5170 / Intel 80286
- IBM PC 5150 (1982) / Intel 8088
- IBM PCjr / Intel 8088

Testing covers BIOS serial operation, DIRECT UART operation, Hayes-compatible modem dialing (tone and pulse), username/password login, SLIP packet drivers, mTCP networking, TELNET, and DOS web browsers.

## Community Feedback

RetroSLIP has benefited from feedback and suggestions from members of the VOGONS community. Several suggestions and recommendations were incorporated into the project, while others were considered but not adopted.

VOGONS discussion:
https://www.vogons.org/viewtopic.php?t=112205

## Known Limitations

- Testing has primarily been performed in **86Box** rather than on physical vintage hardware.
- Real IBM PC/XT/AT/PCjr hardware has not yet been tested.
- 8250 UART compatibility has been tested in emulation but not on physical vintage hardware.
- Username/password login has only been tested against the **86Box SLIP server** (86Box experimental builds). Other servers may use different prompts. Servers with no login do not need credentials.
- RetroSLIP expects the server to send `SLIP SESSION STARTING` after the password; if it does not, the login is reported as not confirmed and RetroSLIP hangs up.
- DIRECT mode assumes a standard **115200-baud UART reference clock**; unusual UART clocks may need different divisors.
- Only Hayes-compatible modem configurations have been tested.
- Other DOS versions, DR-DOS, FreeDOS and other DOS emulators have not been extensively tested.
- SLIPPER and EtherSLIP have been tested; other SLIP drivers have not been extensively tested.
- MicroWeb has known machine/video/driver-specific compatibility issues documented above.

## License

RetroSLIP is released under the **GNU General Public License v3 (GPLv3)**.

Developed with assistance from AI.

## Complete Screenshot Archive — v3.0.0

All **122** screenshots supplied for the v3.0.0 testing round, in capture order (filenames are timestamps).

### Intel 486 / MS-DOS 6.22

<details>
<summary>Show all 32 screenshots</summary>

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014024.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014024.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014028.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014028.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014031.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014031.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014404.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014404.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014411.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014411.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014421.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014421.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014429.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014429.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014439.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014439.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014449.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014449.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014452.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014452.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014526.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014526.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014530.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014530.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014547.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014547.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014551.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014551.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014558.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014558.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014615.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014615.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014622.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014622.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014637.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014637.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014638.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014638.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014645.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014645.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014703.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014703.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014754.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014754.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014828.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014828.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014842.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014842.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014900.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014900.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014926.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014926.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_014937.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_014937.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_015126.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_015126.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_015508.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_015508.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_015520.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_015520.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_015528.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_015528.png)

![Intel 486 / MS-DOS 6.22 Screenshot_20261204_015535.png](docs/screenshots/archive-v3.0.0/486/Screenshot_20261204_015535.png)

</details>

### Amstrad PC2086

<details>
<summary>Show all 26 screenshots</summary>

![Amstrad PC2086 Screenshot_20261204_013134.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013134.png)

![Amstrad PC2086 Screenshot_20261204_013137.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013137.png)

![Amstrad PC2086 Screenshot_20261204_013141.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013141.png)

![Amstrad PC2086 Screenshot_20261204_013153.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013153.png)

![Amstrad PC2086 Screenshot_20261204_013225.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013225.png)

![Amstrad PC2086 Screenshot_20261204_013234.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013234.png)

![Amstrad PC2086 Screenshot_20261204_013236.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013236.png)

![Amstrad PC2086 Screenshot_20261204_013247.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013247.png)

![Amstrad PC2086 Screenshot_20261204_013309.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013309.png)

![Amstrad PC2086 Screenshot_20261204_013315.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013315.png)

![Amstrad PC2086 Screenshot_20261204_013320.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013320.png)

![Amstrad PC2086 Screenshot_20261204_013328.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013328.png)

![Amstrad PC2086 Screenshot_20261204_013332.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013332.png)

![Amstrad PC2086 Screenshot_20261204_013334.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013334.png)

![Amstrad PC2086 Screenshot_20261204_013344.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013344.png)

![Amstrad PC2086 Screenshot_20261204_013349.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013349.png)

![Amstrad PC2086 Screenshot_20261204_013403.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013403.png)

![Amstrad PC2086 Screenshot_20261204_013411.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013411.png)

![Amstrad PC2086 Screenshot_20261204_013417.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013417.png)

![Amstrad PC2086 Screenshot_20261204_013422.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013422.png)

![Amstrad PC2086 Screenshot_20261204_013533.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013533.png)

![Amstrad PC2086 Screenshot_20261204_013555.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013555.png)

![Amstrad PC2086 Screenshot_20261204_013941.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013941.png)

![Amstrad PC2086 Screenshot_20261204_013944.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013944.png)

![Amstrad PC2086 Screenshot_20261204_013946.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013946.png)

![Amstrad PC2086 Screenshot_20261204_013957.png](docs/screenshots/archive-v3.0.0/amstrad-pc2086/Screenshot_20261204_013957.png)

</details>

### IBM PC AT Model 5170

<details>
<summary>Show all 28 screenshots</summary>

![IBM PC AT Model 5170 Screenshot_20261204_010503.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_010503.png)

![IBM PC AT Model 5170 Screenshot_20261204_010507.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_010507.png)

![IBM PC AT Model 5170 Screenshot_20261204_010509.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_010509.png)

![IBM PC AT Model 5170 Screenshot_20261204_010514.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_010514.png)

![IBM PC AT Model 5170 Screenshot_20261204_010601.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_010601.png)

![IBM PC AT Model 5170 Screenshot_20261204_010622.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_010622.png)

![IBM PC AT Model 5170 Screenshot_20261204_010625.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_010625.png)

![IBM PC AT Model 5170 Screenshot_20261204_010654.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_010654.png)

![IBM PC AT Model 5170 Screenshot_20261204_010707.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_010707.png)

![IBM PC AT Model 5170 Screenshot_20261204_010721.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_010721.png)

![IBM PC AT Model 5170 Screenshot_20261204_010738.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_010738.png)

![IBM PC AT Model 5170 Screenshot_20261204_010747.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_010747.png)

![IBM PC AT Model 5170 Screenshot_20261204_011251.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_011251.png)

![IBM PC AT Model 5170 Screenshot_20261204_011253.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_011253.png)

![IBM PC AT Model 5170 Screenshot_20261204_011254.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_011254.png)

![IBM PC AT Model 5170 Screenshot_20261204_011256.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_011256.png)

![IBM PC AT Model 5170 Screenshot_20261204_011259.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_011259.png)

![IBM PC AT Model 5170 Screenshot_20261204_011306.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_011306.png)

![IBM PC AT Model 5170 Screenshot_20261204_011312.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_011312.png)

![IBM PC AT Model 5170 Screenshot_20261204_012930.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_012930.png)

![IBM PC AT Model 5170 Screenshot_20261204_012938.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_012938.png)

![IBM PC AT Model 5170 Screenshot_20261204_013005.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_013005.png)

![IBM PC AT Model 5170 Screenshot_20261204_013015.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_013015.png)

![IBM PC AT Model 5170 Screenshot_20261204_013019.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_013019.png)

![IBM PC AT Model 5170 Screenshot_20261204_013039.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_013039.png)

![IBM PC AT Model 5170 Screenshot_20261204_013055.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_013055.png)

![IBM PC AT Model 5170 Screenshot_20261204_013059.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_013059.png)

![IBM PC AT Model 5170 Screenshot_20261204_013108.png](docs/screenshots/archive-v3.0.0/ibm-at-5170/Screenshot_20261204_013108.png)

</details>

### IBM PC 5150

<details>
<summary>Show all 14 screenshots</summary>

![IBM PC 5150 Screenshot_20261204_004220.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_004220.png)

![IBM PC 5150 Screenshot_20261204_004227.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_004227.png)

![IBM PC 5150 Screenshot_20261204_004231.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_004231.png)

![IBM PC 5150 Screenshot_20261204_004924.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_004924.png)

![IBM PC 5150 Screenshot_20261204_004936.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_004936.png)

![IBM PC 5150 Screenshot_20261204_005019.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_005019.png)

![IBM PC 5150 Screenshot_20261204_005045.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_005045.png)

![IBM PC 5150 Screenshot_20261204_005100.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_005100.png)

![IBM PC 5150 Screenshot_20261204_005228.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_005228.png)

![IBM PC 5150 Screenshot_20261204_005231.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_005231.png)

![IBM PC 5150 Screenshot_20261204_005235.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_005235.png)

![IBM PC 5150 Screenshot_20261204_005243.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_005243.png)

![IBM PC 5150 Screenshot_20261204_005417.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_005417.png)

![IBM PC 5150 Screenshot_20261204_005512.png](docs/screenshots/archive-v3.0.0/ibm-pc5150/Screenshot_20261204_005512.png)

</details>

### IBM PCjr

<details>
<summary>Show all 22 screenshots</summary>

![IBM PCjr Screenshot_20261204_011550.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_011550.png)

![IBM PCjr Screenshot_20261204_011554.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_011554.png)

![IBM PCjr Screenshot_20261204_011559.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_011559.png)

![IBM PCjr Screenshot_20261204_011702.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_011702.png)

![IBM PCjr Screenshot_20261204_011721.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_011721.png)

![IBM PCjr Screenshot_20261204_011737.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_011737.png)

![IBM PCjr Screenshot_20261204_011750.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_011750.png)

![IBM PCjr Screenshot_20261204_011753.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_011753.png)

![IBM PCjr Screenshot_20261204_011823.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_011823.png)

![IBM PCjr Screenshot_20261204_011840.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_011840.png)

![IBM PCjr Screenshot_20261204_011955.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_011955.png)

![IBM PCjr Screenshot_20261204_012005.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_012005.png)

![IBM PCjr Screenshot_20261204_012019.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_012019.png)

![IBM PCjr Screenshot_20261204_012027.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_012027.png)

![IBM PCjr Screenshot_20261204_012048.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_012048.png)

![IBM PCjr Screenshot_20261204_012102.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_012102.png)

![IBM PCjr Screenshot_20261204_012108.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_012108.png)

![IBM PCjr Screenshot_20261204_012406.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_012406.png)

![IBM PCjr Screenshot_20261204_012411.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_012411.png)

![IBM PCjr Screenshot_20261204_012413.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_012413.png)

![IBM PCjr Screenshot_20261204_012552.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_012552.png)

![IBM PCjr Screenshot_20261204_012557.png](docs/screenshots/archive-v3.0.0/ibm-pcjr/Screenshot_20261204_012557.png)

</details>
