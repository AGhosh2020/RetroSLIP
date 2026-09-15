# RetroSLIP

**Hayes-compatible SLIP dialer for DOS**

RetroSLIP is a lightweight SLIP dialer for DOS designed to work with Hayes-compatible serial modems. It provides modem initialization, dialing, optional login/password handling, SLIP connection setup, and modem hang-up functionality.

## Version

**Current version: v2.0.0**

RetroSLIP v2.0.0 introduces a compatibility-first BIOS serial backend while retaining an optional direct UART backend for high-speed serial operation.

### What's new in v2.0.0

- **BIOS backend is now the default.** RetroSLIP uses BIOS INT 14h serial services and reads the COM-port I/O address from the BIOS Data Area (BDA).
- This avoids assuming traditional PC mappings such as COM1 = `03F8h` and COM2 = `02F8h`, which is important on machines such as the IBM PCjr.
- Added an optional **DIRECT UART** backend for high-speed operation.
- `/DIRECT=xxxx` and `/UART=xxxx` are aliases for explicit UART I/O-base selection.
- BIOS mode supports standard BIOS serial rates through **9600 bps**.
- DIRECT mode supports high-speed UART rates up to **115200 bps**.
- `56000` is accepted as an input value and internally mapped to the standard UART rate **57600 bps**.
- Improved compatibility with older DOS systems and unusual COM-port mappings.
- `/H` and `/HANGUP` can be used without specifying a baud rate.
- Hang-up uses the BIOS-discovered COM address and successfully reports modem `NO CARRIER` when the connection is terminated.

## Current v2.0.0 Screenshot

The following screenshot shows the current **RetroSLIP v2.0.0** command-line interface and usage information:

![RetroSLIP v2.0.0 current version](docs/screenshots/rslip-current-version.png)

### Previous v1.1.0 Screenshot

The previous v1.1.0 screenshot is intentionally retained for historical/reference purposes:

![RetroSLIP v1.1.0 previous version](docs/screenshots/rslip-v1.1.0.png)

The older screenshot documents the previous command-line interface. The v2.0.0 interface and serial backend behavior are documented above.

## Features

- Hayes-compatible modem dialing
- SLIP connection support
- Serial COM1–COM4 support
- **BIOS INT 14h serial backend** using the BIOS Data Area for COM-port discovery
- Optional **DIRECT UART backend** with an explicitly supplied I/O base
- BIOS serial rates through 9600 bps
- High-speed DIRECT UART rates up to 115200 bps
- `56000` bps input accepted and internally mapped to `57600` bps
- Optional username and password login
- Modem hang-up using `/H` or `/HANGUP`
- Case-insensitive command-line options
- Designed for DOS and older PC-compatible systems
- Compatible with the **SLIPPER** SLIP driver and **mTCP** networking stack

## Usage

```text
RSLIP COMx baud phone [user] [password] [OPTION]
RSLIP COMx /H or /HANGUP
```

### Arguments

| Argument | Description |
|---|---|
| `COMx` / `1\|2\|3\|4` | Serial port, COM1 through COM4 |
| `baud` | BIOS: standard rates through 9600; DIRECT: rates up to 115200; `56000` maps to `57600` |
| `phone` | Telephone number to dial |
| `user` | Optional login username |
| `password` | Optional login password |
| `/TONE` | Use tone dialing (`ATDT`); default |
| `/PULSE` | Use pulse dialing (`ATDP`) |
| `/H` | Hang up an active modem connection; **no baud rate is accepted** |
| `/HANGUP` | Alias for `/H`; **no baud rate is accepted** |
| `/DIRECT=xxxx` | Use DIRECT UART mode at the specified hexadecimal I/O base |
| `/UART=xxxx` | Alias for `/DIRECT=xxxx` |

### Examples

BIOS mode:

```text
RSLIP COM1 2400 5551234
RSLIP COM2 9600 5551234 user password
RSLIP COM1 9600 5551234 /TONE
RSLIP COM1 1200 5551234 /PULSE
RSLIP COM2 /H
RSLIP COM2 /HANGUP
```

High-speed DIRECT mode:

```text
RSLIP COM1 57600 5551234 /DIRECT=03F8
RSLIP COM1 56000 5551234 /DIRECT=03F8
RSLIP COM2 57600 5551234 /UART=02F8
RSLIP COM1 115200 5551234 /DIRECT=03F8
```

`/DIRECT=xxxx` and `/UART=xxxx` require the user to supply the actual UART I/O base. DIRECT mode does not assume a COM-port address.

## Hang-up

The hang-up command does not require a baud rate:

```text
RSLIP COM1 /H
RSLIP COM2 /HANGUP
```

In **v2.0.0, `/H` and `/HANGUP` no longer accept a baud-rate argument**. The hang-up command is intentionally independent of baud-rate selection and must be used in the following form:

```text
RSLIP COM1 /H
RSLIP COM2 /HANGUP
```

A command such as `RSLIP COM2 28800 /H` is **not a valid v2.0.0 hang-up command**.

After hang-up, RetroSLIP reports the modem result and confirms that the connection was terminated. In testing, the modem returned `NO CARRIER` after the hang-up sequence.

If **Ctrl+Alt+Del** is pressed while a modem connection is active, the modem may remain connected. Run `/H` or `/HANGUP` before reconnecting.

## Using RetroSLIP with SLIPPER and mTCP

RetroSLIP can be used with the **SLIPPER** SLIP driver and **mTCP**.

The networking configuration used for the current multi-machine tests is intentionally the **same mTCP configuration on all machines**. This keeps the tests focused on the DOS machine, UART, modem, and packet-driver layer rather than changing the TCP/IP configuration between systems.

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

This same configuration was used across the current DOS/86Box machine tests, including the 486, IBM PC AT Model 5170, IBM PC 5150, IBM PCjr, and Amstrad PC2086 tests.

For the 86Box SLIRP modem test environment, `0000` / `0.0.0.0` are used as the dial-up test values. These are specific to the 86Box test environment and are not RetroSLIP default telephone numbers.

## Current Compatibility Testing

### Intel 486 / MS-DOS 6.22

Primary high-speed test environment:

```text
86Box
MS-DOS 6.22
Intel 486 Socket 3
ASUS PVI-486SP3
16 MB RAM
Hayes-compatible modem
16550-compatible UART
COM2
56000 input -> 57600 UART rate
SLIPPER 1.5
mTCP
```

RetroSLIP successfully establishes the SLIP connection at the high-speed DIRECT UART setting. SLIPPER and mTCP networking work, including successful 4/4 ping tests. Arachne also works through the full RetroSLIP -> SLIPPER -> mTCP stack.

![486 mTCP ping](docs/screenshots/v2.0.0/486-mtcp-ping.png)

![486 Arachne web access](docs/screenshots/v2.0.0/486-arachne-google.png)

### Amstrad PC2086 / Intel 8086 @ 8 MHz

The Amstrad PC2086 test demonstrates that an 8086-class system can use RetroSLIP at high speed:

```text
Amstrad PC2086
Intel 8086 @ 8 MHz
640 KB RAM
MS-DOS 3.30A
COM1
DIRECT UART 03F8h
56000 input -> 57600 UART rate
SLIPPER 1.5
mTCP
```

The full stack works successfully. mTCP ping completed with **4/4 replies received**, and MicroWeb successfully loaded Wiby and FrogFind.

![Amstrad PC2086 RetroSLIP at 57600 bps](docs/screenshots/v2.0.0/pc2086-rslip-direct-57600.png)

![Amstrad PC2086 SLIPPER](docs/screenshots/v2.0.0/pc2086-slipper-56000.png)

![Amstrad PC2086 mTCP ping](docs/screenshots/v2.0.0/pc2086-mtcp-ping.png)

![Amstrad PC2086 MicroWeb loading Wiby](docs/screenshots/v2.0.0/pc2086-microweb-wiby.png)

### IBM PC AT Model 5170 / Intel 80286

The IBM PC AT Model 5170 was tested with the **BIOS backend**, using the BIOS-discovered COM1 address and 9600 bps. The full RetroSLIP -> SLIPPER -> mTCP stack works, and MicroWeb successfully loads web pages such as Wiby.

![IBM PC AT Model 5170 RetroSLIP BIOS backend](docs/screenshots/v2.0.0/at5170-rslip-bios-9600.png)

![IBM PC AT Model 5170 mTCP ping](docs/screenshots/v2.0.0/at5170-mtcp-ping.png)

![IBM PC AT Model 5170 MicroWeb Wiby](docs/screenshots/v2.0.0/at5170-microweb-wiby.png)

An earlier IBM PC AT Model 5170 test at **1200 bps** also successfully demonstrated mTCP TELNET connectivity:

![IBM PC AT Model 5170 mTCP TELNET at 1200 bps](docs/screenshots/ibm-at-pc-dos-3-1200-mtcp-telnet.png)


### IBM PC 5150 (1982) / Intel 8088

The IBM PC 5150 was tested with the BIOS backend at 9600 bps. RetroSLIP, SLIPPER, and mTCP networking work successfully; the mTCP configuration is the same as the other current tests.

MicroWeb is a separate issue on this machine. It can initialize its network interface, but the video initialization/selection stage can result in a black screen and/or **Divide overflow**. This was also reproduced when testing MicroWeb without RetroSLIP and SLIPPER initialized, so it is **not currently considered a confirmed RetroSLIP or SLIPPER problem**.

The exact cause has not been determined. It may involve MicroWeb, DOS, video-mode handling, or 86Box emulation.

![IBM PC 5150 RetroSLIP BIOS backend](docs/screenshots/v2.0.0/pc5150-rslip-bios-9600.png)

![IBM PC 5150 mTCP ping](docs/screenshots/v2.0.0/pc5150-mtcp-ping.png)

![IBM PC 5150 MicroWeb video-mode selection](docs/screenshots/v2.0.0/pc5150-microweb-video-init.png)

![IBM PC 5150 MicroWeb black screen after video initialization](docs/screenshots/v2.0.0/pc5150-microweb-black-screen.png)

### IBM PCjr

The IBM PCjr was successfully tested with RetroSLIP using the BIOS backend. Its serial-port mapping is unusual: with no internal modem, the rear RS-232 serial port is logically COM1 while the physical I/O base is `02F8h` / IRQ3. The BIOS backend correctly discovers the address instead of assuming the traditional PC COM1 mapping.

The PCjr test used **EtherSLIP** with mTCP at 9600 bps. The network stack worked and mTCP ping completed with **4/4 replies received**.

![IBM PCjr EtherSLIP configuration](docs/screenshots/v2.0.0/pcjr-etherslip-9600.png)

![IBM PCjr mTCP ping](docs/screenshots/v2.0.0/pcjr-mtcp-ping.png)

MicroWeb was also tested on the PCjr, but video/graphics initialization did not work reliably. This is documented as a MicroWeb compatibility issue rather than a confirmed RetroSLIP networking failure.

## SLIPPER vs EtherSLIP

Both SLIPPER and EtherSLIP can provide a packet-driver interface for DOS networking, but in the current tests **EtherSLIP is noticeably slower than SLIPPER**.

- **SLIPPER** is the preferred packet driver when it works correctly on the target machine.
- **EtherSLIP** is useful as a compatibility alternative and was successfully used on the IBM PCjr and 486 tests.
- The difference is most noticeable in interactive applications such as DOS web browsers and TELNET, where lower serial/network throughput becomes apparent.

This is a packet-driver performance observation from the current test environments, not a claim that every hardware or emulator configuration will produce exactly the same performance.

## Web Browser Testing

RetroSLIP has been tested with DOS web browsers through the RetroSLIP -> packet driver -> mTCP networking stack.

### Arachne

Arachne works successfully on the 486 test system with RetroSLIP, SLIPPER, and mTCP. Web pages can be loaded through the network connection.

### MicroWeb

**MicroWeb is a current open-source DOS web browser project designed to run on minimal/vintage hardware.** It is not being treated here as an old 30-year-old browser.

MicroWeb results are mixed across machines:

| Machine | MicroWeb result |
|---|---|
| Intel 486 | SLIPPER can produce **Divide overflow**; EtherSLIP can load FrogFind but may eventually freeze |
| Amstrad PC2086 (8086 @ 8 MHz) | **Works**; Wiby and FrogFind successfully loaded |
| IBM PC AT Model 5170 | **Works** with the full RetroSLIP + SLIPPER + mTCP stack; Wiby successfully loaded |
| IBM PC 5150 | **Fails during/after video initialization** with black screen and/or Divide overflow; also reproduced without RetroSLIP/SLIPPER |
| IBM PCjr | **Video/graphics initialization issue**; networking itself works with EtherSLIP + mTCP |

The MicroWeb failures on the 486, PC 5150, and PCjr are not currently attributed to a single RetroSLIP bug. The exact cause remains undetermined where noted above.

The existing MicroWeb divide-overflow screenshot from earlier testing is retained as well:

![MicroWeb Divide overflow](docs/screenshots/microweb-divide-overflow.png)

MicroWeb project: https://github.com/jhhoward/MicroWeb

## Software References

- **mTCP:** https://www.brutman.com/mTCP/
- **SLIPPER (SLIPPR15):** https://dos.retropc.se/network/tcpip/general/slippr15.zip
- **EtherSLIP:** https://github.com/mbbrutman/EtherSLIP
- **DOS TCP/IP networking archive:** https://dos.retropc.se/network/tcpip/general/00_index.htm
- **MicroWeb:** https://github.com/jhhoward/MicroWeb
- **Arachne for MS-DOS:** https://archive.org/details/msdos_arachne
- **86Box:** https://86box.net/
- **86Box GitHub:** https://github.com/86Box/86Box

RetroSLIP itself does not provide the TCP/IP stack. Networking is handled by software such as SLIPPER, EtherSLIP, and mTCP.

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

The following baud-rate configurations have been tested successfully:

- **1200 bps** — IBM AT Model 5170 test
- **9600 bps** — BIOS-backend tests including IBM PC 5150 and IBM PCjr
- **56,000 bps input -> 57,600 bps UART rate** — high-speed DIRECT UART tests including the 486 and Amstrad PC2086

Other standard UART baud rates are supported by the program, including:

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

RetroSLIP v2.0.0 was compiled with **Borland Turbo C 2.01** and tested primarily in **86Box**.

Current compatibility testing includes:

- MS-DOS 6.22 on Intel 486
- Amstrad PC2086 / Intel 8086 @ 8 MHz
- IBM PC AT Model 5170 / Intel 80286
- IBM PC 5150 (1982) / Intel 8088
- IBM PCjr / Intel 8088

Testing covers BIOS serial operation, DIRECT UART operation, Hayes-compatible modem dialing, SLIP packet drivers, mTCP networking, TELNET, and DOS web browsers.

## Community Feedback

RetroSLIP has benefited from feedback and suggestions from members of the VOGONS community. Several suggestions and recommendations were incorporated into the project, while others were considered but not adopted.

This community feedback helped influence RetroSLIP's development, compatibility testing, and documentation, particularly during the development of v2.0.0.

VOGONS discussion:
https://www.vogons.org/viewtopic.php?t=112205

## Known Limitations

- Testing has primarily been performed in **86Box** rather than on physical vintage hardware.
- Real IBM PC/XT/AT/PCjr hardware has not yet been tested.
- 8250 UART compatibility has been tested in emulation but not on physical vintage hardware.
- The primary high-speed DIRECT UART tests assume a standard **115200-baud UART reference clock**.
- Unusual UART clocks may require different divisors in DIRECT mode.
- Only Hayes-compatible modem configurations have been tested.
- Other DOS versions have not been extensively tested.
- DR-DOS and FreeDOS have not been extensively tested.
- Other DOS emulators have not been extensively tested.
- SLIPPER and EtherSLIP have been tested; other SLIP drivers have not been extensively tested.
- MicroWeb has known machine/video/driver-specific compatibility issues documented above.

## Video Demo

**RetroSLIP v2.0.0 demo:**

https://www.youtube.com/watch?v=V9WMD1h2ED8

The demo shows RetroSLIP running on MS-DOS 6.22 in 86Box with a Hayes-compatible modem, high-speed serial operation, SLIPPER, mTCP, and DOS Internet access.

## License

RetroSLIP is released under the **GNU General Public License v3 (GPLv3)**.

Developed with assistance from AI.

## Complete Screenshot Archive

The complete screenshot archive below preserves **all screenshots supplied for the v2.0.0 compatibility and development documentation**.

**Total archived screenshots: 149**

The screenshots are grouped by the folders from the supplied archive. The main sections above use selected screenshots for readability; this archive keeps the complete collection available in the repository.

### Amstrad PC 2086

<details>
<summary>Show all screenshots</summary>

![Amstrad PC 2086/86Box_1yAHgOwI3T.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_1yAHgOwI3T.png)

![Amstrad PC 2086/86Box_3GZvJwFZya.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_3GZvJwFZya.png)

![Amstrad PC 2086/86Box_6OyfQYkmBl.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_6OyfQYkmBl.png)

![Amstrad PC 2086/86Box_At8LbqfYo6.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_At8LbqfYo6.png)

![Amstrad PC 2086/86Box_BkqZM2Q5CA.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_BkqZM2Q5CA.png)

![Amstrad PC 2086/86Box_FRlhSxnOCS.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_FRlhSxnOCS.png)

![Amstrad PC 2086/86Box_FyPrtOzVmw.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_FyPrtOzVmw.png)

![Amstrad PC 2086/86Box_GuCDupW7Vb.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_GuCDupW7Vb.png)

![Amstrad PC 2086/86Box_KUMvXArICC.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_KUMvXArICC.png)

![Amstrad PC 2086/86Box_LfEG2Exet2.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_LfEG2Exet2.png)

![Amstrad PC 2086/86Box_Lzzl9iCBYS.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_Lzzl9iCBYS.png)

![Amstrad PC 2086/86Box_NL7y2rRb7W.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_NL7y2rRb7W.png)

![Amstrad PC 2086/86Box_PUO7rGXUyP.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_PUO7rGXUyP.png)

![Amstrad PC 2086/86Box_UK7UV2wdJ2.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_UK7UV2wdJ2.png)

![Amstrad PC 2086/86Box_a7axMh3YZD.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_a7axMh3YZD.png)

![Amstrad PC 2086/86Box_co3MBcVVL7.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_co3MBcVVL7.png)

![Amstrad PC 2086/86Box_dQJ0RIA1kQ.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_dQJ0RIA1kQ.png)

![Amstrad PC 2086/86Box_daMSN9lskU.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_daMSN9lskU.png)

![Amstrad PC 2086/86Box_gFO3mFWrXE.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_gFO3mFWrXE.png)

![Amstrad PC 2086/86Box_nXaK1FMgxA.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_nXaK1FMgxA.png)

![Amstrad PC 2086/86Box_nfaZEJKck4.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_nfaZEJKck4.png)

![Amstrad PC 2086/86Box_qkbm7TnbuV.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_qkbm7TnbuV.png)

![Amstrad PC 2086/86Box_skS4wMpD3h.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_skS4wMpD3h.png)

![Amstrad PC 2086/86Box_sxTknjia9h.png](docs/screenshots/archive/Amstrad%20PC%202086/86Box_sxTknjia9h.png)

</details>

### IBM PC AT Model 5170

<details>
<summary>Show all screenshots</summary>

![IBM PC AT Model 5170/86Box_3NJ0MLLXbr.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_3NJ0MLLXbr.png)

![IBM PC AT Model 5170/86Box_4jy1ITptHN.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_4jy1ITptHN.png)

![IBM PC AT Model 5170/86Box_BSnLoBR4Mw.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_BSnLoBR4Mw.png)

![IBM PC AT Model 5170/86Box_CsuiI99K9C.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_CsuiI99K9C.png)

![IBM PC AT Model 5170/86Box_DHQN1E8Jro.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_DHQN1E8Jro.png)

![IBM PC AT Model 5170/86Box_FAUOWCTQZd.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_FAUOWCTQZd.png)

![IBM PC AT Model 5170/86Box_G7JCpD6MQE.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_G7JCpD6MQE.png)

![IBM PC AT Model 5170/86Box_H5nuYj3V8t.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_H5nuYj3V8t.png)

![IBM PC AT Model 5170/86Box_HUJ2KfS3LR.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_HUJ2KfS3LR.png)

![IBM PC AT Model 5170/86Box_Jd2ZdCl4VT.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_Jd2ZdCl4VT.png)

![IBM PC AT Model 5170/86Box_LShZhOfR1E.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_LShZhOfR1E.png)

![IBM PC AT Model 5170/86Box_LXeAjqfc23.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_LXeAjqfc23.png)

![IBM PC AT Model 5170/86Box_NVxLRysFOz.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_NVxLRysFOz.png)

![IBM PC AT Model 5170/86Box_Oa1fBmG4Gk.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_Oa1fBmG4Gk.png)

![IBM PC AT Model 5170/86Box_P1Sobjfu8S.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_P1Sobjfu8S.png)

![IBM PC AT Model 5170/86Box_VCsYU4xKg6.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_VCsYU4xKg6.png)

![IBM PC AT Model 5170/86Box_VzN5sslMWD.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_VzN5sslMWD.png)

![IBM PC AT Model 5170/86Box_XFnwSUcNo9.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_XFnwSUcNo9.png)

![IBM PC AT Model 5170/86Box_Z1cmEEDVu8.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_Z1cmEEDVu8.png)

![IBM PC AT Model 5170/86Box_ajROs0ixkh.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_ajROs0ixkh.png)

![IBM PC AT Model 5170/86Box_b1w063QYew.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_b1w063QYew.png)

![IBM PC AT Model 5170/86Box_bzbdehl9VC.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_bzbdehl9VC.png)

![IBM PC AT Model 5170/86Box_dYXDGU7S59.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_dYXDGU7S59.png)

![IBM PC AT Model 5170/86Box_e52osFb6km.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_e52osFb6km.png)

![IBM PC AT Model 5170/86Box_hbaNqS0JB5.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_hbaNqS0JB5.png)

![IBM PC AT Model 5170/86Box_jAtigIHelG.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_jAtigIHelG.png)

![IBM PC AT Model 5170/86Box_jXOITIUxyB.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_jXOITIUxyB.png)

![IBM PC AT Model 5170/86Box_qTKwBWIsc3.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_qTKwBWIsc3.png)

![IBM PC AT Model 5170/86Box_tcI1eOSSCQ.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_tcI1eOSSCQ.png)

![IBM PC AT Model 5170/86Box_uLsB3AsmKL.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_uLsB3AsmKL.png)

![IBM PC AT Model 5170/86Box_w1BmKVxbcp.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_w1BmKVxbcp.png)

![IBM PC AT Model 5170/86Box_w4zBqkjs4p.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_w4zBqkjs4p.png)

![IBM PC AT Model 5170/86Box_wXcwrtgEZh.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_wXcwrtgEZh.png)

![IBM PC AT Model 5170/86Box_zuGKcKXTkA.png](docs/screenshots/archive/IBM%20PC%20AT%20Model%205170/86Box_zuGKcKXTkA.png)

</details>

### IBM PC Model 5150 1982

<details>
<summary>Show all screenshots</summary>

![IBM PC Model 5150 1982/86Box_0fYKc0mh8w.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_0fYKc0mh8w.png)

![IBM PC Model 5150 1982/86Box_69Do6a0NLT.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_69Do6a0NLT.png)

![IBM PC Model 5150 1982/86Box_6mjjFggY5p.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_6mjjFggY5p.png)

![IBM PC Model 5150 1982/86Box_AVDMyVm7ir.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_AVDMyVm7ir.png)

![IBM PC Model 5150 1982/86Box_EExveYF3lj.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_EExveYF3lj.png)

![IBM PC Model 5150 1982/86Box_GljA8Oz0VP.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_GljA8Oz0VP.png)

![IBM PC Model 5150 1982/86Box_I4NZlXekmf.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_I4NZlXekmf.png)

![IBM PC Model 5150 1982/86Box_KUIIxmyM13.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_KUIIxmyM13.png)

![IBM PC Model 5150 1982/86Box_McGbkaZXpd.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_McGbkaZXpd.png)

![IBM PC Model 5150 1982/86Box_UmwRehtXmG.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_UmwRehtXmG.png)

![IBM PC Model 5150 1982/86Box_aWCNLB1HkS.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_aWCNLB1HkS.png)

![IBM PC Model 5150 1982/86Box_jxl9yq9WgR.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_jxl9yq9WgR.png)

![IBM PC Model 5150 1982/86Box_ki7taUrWOF.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_ki7taUrWOF.png)

![IBM PC Model 5150 1982/86Box_mUL9ariiOv.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_mUL9ariiOv.png)

![IBM PC Model 5150 1982/86Box_oZVXtH35ma.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_oZVXtH35ma.png)

![IBM PC Model 5150 1982/86Box_obLwwk4SI2.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_obLwwk4SI2.png)

![IBM PC Model 5150 1982/86Box_rr4HuVoIb5.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_rr4HuVoIb5.png)

![IBM PC Model 5150 1982/86Box_vOIeeakGZM.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_vOIeeakGZM.png)

![IBM PC Model 5150 1982/86Box_vSMRms8Afk.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_vSMRms8Afk.png)

![IBM PC Model 5150 1982/86Box_y3HnFt86XA.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/86Box_y3HnFt86XA.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/86Box_9gTGwur0xB.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/86Box_9gTGwur0xB.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/86Box_GSWHAiVM4X.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/86Box_GSWHAiVM4X.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/86Box_HIuccRGTc5.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/86Box_HIuccRGTc5.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/86Box_HeVU6d7ZVx.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/86Box_HeVU6d7ZVx.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/86Box_Qm7mFMd7e5.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/86Box_Qm7mFMd7e5.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/86Box_aUKwsZgiK1.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/86Box_aUKwsZgiK1.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/86Box_jho9jLciPE.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/86Box_jho9jLciPE.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/86Box_r4pDLzvVQ0.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/86Box_r4pDLzvVQ0.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/86Box_tuDgQyCJM8.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/86Box_tuDgQyCJM8.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/86Box_uJ8x3FildI.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/86Box_uJ8x3FildI.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/Directly connecting to microweb just configuring MTCP SET/86Box_1EVulC8jn7.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/Directly%20connecting%20to%20microweb%20just%20configuring%20MTCP%20SET/86Box_1EVulC8jn7.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/Directly connecting to microweb just configuring MTCP SET/86Box_NXyGWqGQmj.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/Directly%20connecting%20to%20microweb%20just%20configuring%20MTCP%20SET/86Box_NXyGWqGQmj.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/Directly connecting to microweb just configuring MTCP SET/86Box_o2Mb5ns79k.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/Directly%20connecting%20to%20microweb%20just%20configuring%20MTCP%20SET/86Box_o2Mb5ns79k.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/Microweb Problem with RetroSLIP, SLIPPER & MTCP/86Box_AGmxj2oPbx.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/Microweb%20Problem%20with%20RetroSLIP,%20SLIPPER%20&%20MTCP/86Box_AGmxj2oPbx.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/Microweb Problem with RetroSLIP, SLIPPER & MTCP/86Box_CsnloMaxz8.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/Microweb%20Problem%20with%20RetroSLIP,%20SLIPPER%20&%20MTCP/86Box_CsnloMaxz8.png)

![IBM PC Model 5150 1982/MicroWeb as Expanded Memory Needed/Microweb Problem with RetroSLIP, SLIPPER & MTCP/86Box_KFjCNpXz3L.png](docs/screenshots/archive/IBM%20PC%20Model%205150%201982/MicroWeb%20as%20Expanded%20Memory%20Needed/Microweb%20Problem%20with%20RetroSLIP,%20SLIPPER%20&%20MTCP/86Box_KFjCNpXz3L.png)

</details>

### IBM PCjr

<details>
<summary>Show all screenshots</summary>

![IBM PCjr/86Box_3pCaGehmXx.png](docs/screenshots/archive/IBM%20PCjr/86Box_3pCaGehmXx.png)

![IBM PCjr/86Box_6YvZGygN2D.png](docs/screenshots/archive/IBM%20PCjr/86Box_6YvZGygN2D.png)

![IBM PCjr/86Box_Bc38YAvMrj.png](docs/screenshots/archive/IBM%20PCjr/86Box_Bc38YAvMrj.png)

![IBM PCjr/86Box_Be6pRyWBg8.png](docs/screenshots/archive/IBM%20PCjr/86Box_Be6pRyWBg8.png)

![IBM PCjr/86Box_Ff0NHEzu2I.png](docs/screenshots/archive/IBM%20PCjr/86Box_Ff0NHEzu2I.png)

![IBM PCjr/86Box_FwMPSQhNyg.png](docs/screenshots/archive/IBM%20PCjr/86Box_FwMPSQhNyg.png)

![IBM PCjr/86Box_M0xNLzQoBF.png](docs/screenshots/archive/IBM%20PCjr/86Box_M0xNLzQoBF.png)

![IBM PCjr/86Box_N3i4dgN7Km.png](docs/screenshots/archive/IBM%20PCjr/86Box_N3i4dgN7Km.png)

![IBM PCjr/86Box_RMdjwMxbvf.png](docs/screenshots/archive/IBM%20PCjr/86Box_RMdjwMxbvf.png)

![IBM PCjr/86Box_Uv4mISor1W.png](docs/screenshots/archive/IBM%20PCjr/86Box_Uv4mISor1W.png)

![IBM PCjr/86Box_WI8bdT6Pzx.png](docs/screenshots/archive/IBM%20PCjr/86Box_WI8bdT6Pzx.png)

![IBM PCjr/86Box_cCYvGBIbZi.png](docs/screenshots/archive/IBM%20PCjr/86Box_cCYvGBIbZi.png)

![IBM PCjr/86Box_iusGkRnUby.png](docs/screenshots/archive/IBM%20PCjr/86Box_iusGkRnUby.png)

![IBM PCjr/86Box_kGRQ8EGarA.png](docs/screenshots/archive/IBM%20PCjr/86Box_kGRQ8EGarA.png)

![IBM PCjr/86Box_n2BI2YcuZV.png](docs/screenshots/archive/IBM%20PCjr/86Box_n2BI2YcuZV.png)

![IBM PCjr/86Box_plzH2fgS42.png](docs/screenshots/archive/IBM%20PCjr/86Box_plzH2fgS42.png)

![IBM PCjr/86Box_qBjlBcPvNM.png](docs/screenshots/archive/IBM%20PCjr/86Box_qBjlBcPvNM.png)

![IBM PCjr/86Box_qncctRhgdF.png](docs/screenshots/archive/IBM%20PCjr/86Box_qncctRhgdF.png)

![IBM PCjr/86Box_sjwAdHxXLN.png](docs/screenshots/archive/IBM%20PCjr/86Box_sjwAdHxXLN.png)

![IBM PCjr/86Box_xklDvAqwpc.png](docs/screenshots/archive/IBM%20PCjr/86Box_xklDvAqwpc.png)

![IBM PCjr/86Box_zhy2VuYiET.png](docs/screenshots/archive/IBM%20PCjr/86Box_zhy2VuYiET.png)

</details>

### Normal PC Screenshot such as 486 In this case 486

<details>
<summary>Show all screenshots</summary>

![Normal PC Screenshot such as 486 In this case 486/86Box_2lLGbzRI1B.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_2lLGbzRI1B.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_35vShTdunE.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_35vShTdunE.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_3rVCf3LcLq.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_3rVCf3LcLq.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_58yDOMoaAy.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_58yDOMoaAy.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_5KdJ4CnmTj.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_5KdJ4CnmTj.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_93pDFO1OQW.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_93pDFO1OQW.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_A5a3a9nVCx.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_A5a3a9nVCx.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_AO56VzpnPO.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_AO56VzpnPO.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_AqLw3iSst4.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_AqLw3iSst4.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_E8Z0sI8Jb3.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_E8Z0sI8Jb3.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_FyuUwajFIR.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_FyuUwajFIR.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_Gc35MXTuDM.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_Gc35MXTuDM.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_J9lnulMmgQ.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_J9lnulMmgQ.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_LJtiXwTiCD.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_LJtiXwTiCD.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_M4kdEqTOD0.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_M4kdEqTOD0.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_MiRKXux2KG.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_MiRKXux2KG.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_OTfI4qUmIm.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_OTfI4qUmIm.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_PEmUkPZ0Uh.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_PEmUkPZ0Uh.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_RRwGA9SGYg.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_RRwGA9SGYg.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_UFIRUSv7Of.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_UFIRUSv7Of.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_VvHCj9x8aU.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_VvHCj9x8aU.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_ZTaTDxdgah.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_ZTaTDxdgah.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_ZXDyCjpWV9.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_ZXDyCjpWV9.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_cKRonFeXeS.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_cKRonFeXeS.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_dMSS9i1jHd.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_dMSS9i1jHd.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_f3iQcFSGyz.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_f3iQcFSGyz.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_i2E07NS3jR.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_i2E07NS3jR.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_iikojmW9U2.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_iikojmW9U2.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_lBdcMTHhT6.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_lBdcMTHhT6.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_mkREsdryCP.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_mkREsdryCP.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_pTwwdS0eki.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_pTwwdS0eki.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_xCCl96I028.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_xCCl96I028.png)

![Normal PC Screenshot such as 486 In this case 486/86Box_zOz5quDqYJ.png](docs/screenshots/archive/Normal%20PC%20Screenshot%20such%20as%20486%20In%20this%20case%20486/86Box_zOz5quDqYJ.png)

</details>

### Root

<details>
<summary>Show all screenshots</summary>

![rslip-current-version.png](docs/screenshots/archive/rslip-current-version.png)

</details>
