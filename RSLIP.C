#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos.h>
#include <ctype.h>

#define PROGRAM_NAME "RetroSLIP"
#define PROGRAM_SHORT_NAME "RSLIP"
#define VERSION "v3.0.0"

/*
 * RetroSLIP serial backends:
 *
 *   BIOS   - default. Uses DOS BIOS INT 14h serial services and the BIOS
 *            Data Area (BDA) to discover the COM-port address.
 *            This is the compatibility-first mode and avoids assuming
 *            traditional COM1=03F8h, COM2=02F8h, etc.
 *
 *   DIRECT - optional expert mode. The user supplies the UART I/O base
 *            explicitly (/DIRECT=03F8). This preserves high-speed rates
 *            such as 19200..115200 which standard INT 14h services may not
 *            provide.
 *
 * Direct mode assumes a standard 115200-baud UART reference clock. It is intentionally
 * explicit because UART clocks and port assignments are machine-dependent.
 */

#define BACKEND_BIOS   0
#define BACKEND_DIRECT 1

#define BDA_COM_BASE 0x0000
#define BIOS_TICKS   0x006C
#define UART_CLOCK   115200UL

/* UART register offsets, used only by the DIRECT backend. */
#define DATA (base+0)
#define IER  (base+1)
#define FCR  (base+2)
#define LCR  (base+3)
#define MCR  (base+4)
#define LSR  (base+5)
#define MSR  (base+6)
#define SCR  (base+7)

/* Standard INT 14h baud-rate codes. */
#define BAUD_110   0
#define BAUD_150   1
#define BAUD_300   2
#define BAUD_600   3
#define BAUD_1200  4
#define BAUD_2400  5
#define BAUD_4800  6
#define BAUD_9600  7

#define SERIAL_TIMEOUT_TICKS(sec) ((unsigned)((sec) * 18U))

int port = 1;
int pulse_dial = 0;
int backend = BACKEND_BIOS;
unsigned base = 0;

/* Case-insensitive comparison, for compilers without stricmp(). */
int rslip_strnicmp(const char *a, const char *b, unsigned n)
{
    unsigned char ca, cb;

    while (n && *a && *b) {
        ca = (unsigned char)toupper((unsigned char)*a);
        cb = (unsigned char)toupper((unsigned char)*b);
        if (ca != cb)
            return (int)ca - (int)cb;
        ++a;
        ++b;
        --n;
    }

    if (!n)
        return 0;

    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

int rslip_stricmp(const char *a, const char *b)
{
    unsigned char ca, cb;

    while (*a && *b) {
        ca = (unsigned char)toupper((unsigned char)*a);
        cb = (unsigned char)toupper((unsigned char)*b);
        if (ca != cb)
            return (int)ca - (int)cb;
        ++a;
        ++b;
    }

    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

/* Return the low 16 bits of the BIOS timer tick counter. */
unsigned ticks16(void)
{
    return *((unsigned far *)MK_FP(0x40, BIOS_TICKS));
}

/* Unsigned subtraction deliberately handles 16-bit wrap-around. */
int elapsed(unsigned start, unsigned timeout_ticks)
{
    unsigned now = ticks16();
    return (unsigned)(now - start) >= timeout_ticks;
}

/* Read the serial base address recorded by the BIOS in the BDA. */
unsigned bios_serial_base(int p)
{
    if (p < 1 || p > 4)
        return 0;

    return *((unsigned far *)MK_FP(0x40, BDA_COM_BASE + (p - 1) * 2));
}

void pause_screen(void)
{
    puts("\n-- More -- Press any key...");
    getch();
    puts("");
}

/* Display COM-port information from the BIOS Data Area. */
void print_serial_info(void)
{
    int p;
    unsigned address;

    puts("\nRetroSLIP - Serial Port Information");
    puts("-----------------------------------");
    puts("Source: BIOS Data Area (BDA)\n");

    for (p = 1; p <= 4; p++) {
        address = bios_serial_base(p);

        printf("COM%d:\n", p);

        if (address != 0){
            printf("  I/O Address : %04X\n", address);
        }
        else{
            puts("  I/O Address : Not configured");

        }
                
        if (p==2){
            pause_screen();
        }
        
        puts("");
    }
}
int setport(char *s)
{
    int p = 0;

    if (!s)
        return 0;

    if (rslip_stricmp(s, "COM1") == 0 || rslip_stricmp(s, "1") == 0)
        p = 1;
    else if (rslip_stricmp(s, "COM2") == 0 || rslip_stricmp(s, "2") == 0)
        p = 2;
    else if (rslip_stricmp(s, "COM3") == 0 || rslip_stricmp(s, "3") == 0)
        p = 3;
    else if (rslip_stricmp(s, "COM4") == 0 || rslip_stricmp(s, "4") == 0)
        p = 4;

    if (!p)
        return 0;

    port = p;
    base = bios_serial_base(port);
    /* A zero BDA address is allowed here because DIRECT mode may override it. */
    return 1;
}

/* Parse a hexadecimal UART base address from /DIRECT=xxxx or /DIRECT:xxxx. */
int parse_hex_base(const char *s, unsigned *value)
{
    unsigned long v = 0;
    int digits = 0;
    int c;

    if (!s || !*s || !value)
        return 0;

    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X'))
        s += 2;

    while (*s) {
        c = (unsigned char)*s++;
        if (c >= '0' && c <= '9')
            v = (v << 4) + (unsigned)(c - '0');
        else if (c >= 'A' && c <= 'F')
            v = (v << 4) + (unsigned)(c - 'A' + 10);
        else if (c >= 'a' && c <= 'f')
            v = (v << 4) + (unsigned)(c - 'a' + 10);
        else
            return 0;

        digits++;
        if (v > 0xFFFFUL)
            return 0;
    }

    if (!digits || !v)
        return 0;

    *value = (unsigned)v;
    return 1;
}

/* Accept /DIRECT=03F8 and /DIRECT:03F8. */
int parse_direct_option(const char *s, unsigned *address)
{
    const char *p;

    if (!s || !address)
        return 0;

    if (rslip_stricmp(s, "/DIRECT") == 0 ||
        rslip_stricmp(s, "/UART") == 0)
        return -1; /* option present, but address missing */

    if (!rslip_strnicmp(s, "/DIRECT=", 8) || !rslip_strnicmp(s, "/DIRECT:", 8)) {
        p = s + 8;
        return parse_hex_base(p, address) ? 1 : -1;
    }

    if (!rslip_strnicmp(s, "/UART=", 6) || !rslip_strnicmp(s, "/UART:", 6)) {
        p = s + 6;
        return parse_hex_base(p, address) ? 1 : -1;
    }

    return 0;
}

/* BIOS baud-rate encoding. */
int baud_code(unsigned long baud)
{
    if (baud == 110)  return BAUD_110;
    if (baud == 150)  return BAUD_150;
    if (baud == 300)  return BAUD_300;
    if (baud == 600)  return BAUD_600;
    if (baud == 1200) return BAUD_1200;
    if (baud == 2400) return BAUD_2400;
    if (baud == 4800) return BAUD_4800;
    if (baud == 9600) return BAUD_9600;
    return -1;
}

/* 56000 is retained as a convenience alias for the standard 57600 rate. */
unsigned long normalize_baud(unsigned long baud)
{
    if (baud == 56000UL)
        return 57600UL;
    return baud;
}

/* Initialize the selected serial port through BIOS INT 14h. */
int initserial_bios(unsigned long baud)
{
    union REGS r;
    int code = baud_code(baud);

    if (code < 0)
        return 0;

    r.h.ah = 0x00;
    r.h.al = (unsigned char)((code << 5) | 0x03); /* 8N1 */
    r.x.dx = (unsigned)(port - 1);
    int86(0x14, &r, &r);

    return 1;
}

/* Initialize a UART directly. Only used in explicit /DIRECT mode. */
int initserial_direct(unsigned long baud)
{
    unsigned long d;

    if (!baud || baud > UART_CLOCK || UART_CLOCK % baud)
        return 0;

    d = UART_CLOCK / baud;
    if (!d || d > 65535UL)
        return 0;

    outportb(IER, 0);
    outportb(LCR, 0x80);                 /* divisor latch access */
    outportb(DATA, (unsigned char)d);
    outportb(IER, (unsigned char)(d >> 8));
    outportb(LCR, 0x03);                 /* 8N1 */
    outportb(FCR, 0xC7);                 /* FIFO enable; harmless on 8250 */
    outportb(MCR, 0x0B);                 /* DTR, RTS, OUT2 */

    return 1;
}

int initserial(unsigned long baud)
{
    if (backend == BACKEND_DIRECT)
        return initserial_direct(baud);
    return initserial_bios(baud);
}

/* Direct UART probe. Never called by the default BIOS backend. */
int uart_exists_direct(void)
{
    unsigned char saved_ier;

    /* Scratch register test for 16450/16550-style UARTs. */
    outportb(SCR, 0x55);
    if (inportb(SCR) == 0x55) {
        outportb(SCR, 0xAA);
        if (inportb(SCR) == 0xAA)
            return 1;
    }

    /* Conservative 8250 IER test. */
    saved_ier = inportb(IER);
    outportb(IER, 0x00);
    if (inportb(IER) != 0x00) {
        outportb(IER, saved_ier);
        return 0;
    }

    outportb(IER, 0x0F);
    if (inportb(IER) != 0x0F) {
        outportb(IER, saved_ier);
        return 0;
    }

    outportb(IER, saved_ier);
    return 1;
}

int serial_status(unsigned char *line_status, unsigned char *modem_status)
{
    if (backend == BACKEND_DIRECT) {
        if (line_status)
            *line_status = inportb(LSR);
        if (modem_status)
            *modem_status = inportb(MSR);
        return 1;
    }
    else {
        union REGS r;

        r.h.ah = 0x03;
        r.h.al = 0;
        r.x.dx = (unsigned)(port - 1);
        int86(0x14, &r, &r);

        if (line_status)
            *line_status = r.h.ah;
        if (modem_status)
            *modem_status = r.h.al;
        return 1;
    }
}

int serial_rx_ready(void)
{
    unsigned char line_status;
    serial_status(&line_status, 0);
    return (line_status & 0x01) != 0;
}

int serial_tx_ready(void)
{
    unsigned char line_status;
    serial_status(&line_status, 0);
    return (line_status & 0x20) != 0;
}

int wait_tx_ready(unsigned sec)
{
    unsigned start = ticks16();

    while (!elapsed(start, SERIAL_TIMEOUT_TICKS(sec))) {
        if (serial_tx_ready())
            return 1;
    }

    return 0;
}

int serial_putc(int c, unsigned sec)
{
    if (!wait_tx_ready(sec))
        return 0;

    if (backend == BACKEND_DIRECT) {
        outportb(DATA, (unsigned char)c);
        return 1;
    }
    else {
        union REGS r;

        r.h.ah = 0x01;
        r.h.al = (unsigned char)c;
        r.x.dx = (unsigned)(port - 1);
        int86(0x14, &r, &r);
        return 1;
    }
}

int serial_getc(unsigned *value)
{
    if (backend == BACKEND_DIRECT) {
        if (value)
            *value = (unsigned char)inportb(DATA);
        return 1;
    }
    else {
        union REGS r;

        r.h.ah = 0x02;
        r.x.dx = (unsigned)(port - 1);
        int86(0x14, &r, &r);

        if (value)
            *value = (unsigned char)r.h.al;
        return 1;
    }
}

void flush(unsigned sec)
{
    unsigned start = ticks16();

    while (!elapsed(start, SERIAL_TIMEOUT_TICKS(sec))) {
        if (serial_rx_ready()) {
            unsigned c;
            serial_getc(&c);
        }
    }
}

void putserial(char *s)
{
    while (*s) {
        if (!serial_putc((unsigned char)*s++, 2)) {
            puts("\nTransmit timeout.");
            return;
        }
    }
}

int waitfor(char *want, unsigned sec, int echo)
{
    char line[128];
    unsigned n = 0;
    unsigned start = ticks16();

    line[0] = 0;

    while (!elapsed(start, SERIAL_TIMEOUT_TICKS(sec))) {
        if (serial_rx_ready()) {
            unsigned value;
            char c;

            serial_getc(&value);
            c = (char)value;

            if (echo)
                putchar(c);

            if (c == '\r' || c == '\n') {
                n = 0;
                line[0] = 0;
                continue;
            }

            if (n < sizeof(line) - 1) {
                line[n++] = (char)toupper((unsigned char)c);
                line[n] = '\0';

                /* Detect responses immediately, without waiting for Enter. */
                if (strstr(line, want))
                    return 1;

                /* Detect authentication rejection messages. */
                if (strstr(line, "LOGIN INCORRECT") ||
                    strstr(line, "INVALID LOGIN") ||
                    strstr(line, "INVALID USERNAME") ||
                    strstr(line, "INVALID PASSWORD") ||
                    strstr(line, "PASSWORD INCORRECT") ||
                    strstr(line, "AUTHENTICATION FAILED") ||
                    strstr(line, "ACCESS DENIED"))
                    return -2;

                /* Detect modem and connection errors. */
                if (strstr(line, "BUSY") ||
                    strstr(line, "NO CARRIER") ||
                    strstr(line, "NO ANSWER") ||
                    strstr(line, "ERROR"))
                    return -1;
            }
        }
    }

    return 0;
}


int read_console_line(char *buf, int maxlen, int echo, unsigned timeout_sec)
{
    /* Read keyboard input with a timeout.
    * echo = 0: no echo
    * echo = 1: display typed characters
    * echo = 2: display asterisks
    * Returns 1 when Enter is pressed, 0 on timeout.
    */
    int ch;
    int n = 0;
    unsigned start = ticks16();

    while (!elapsed(start, SERIAL_TIMEOUT_TICKS(timeout_sec))) {

        if (!kbhit())
            continue;

        ch = getch();

        if (ch == '\r' || ch == '\n') {
            buf[n] = '\0';
            putchar('\n');
            return 1;
        }

        if (ch == '\b') {
            if (n > 0) {
                n--;

                if (echo == 1 || echo == 2)
                    printf("\b \b");
            }
            continue;
        }

        if (ch >= 32 && ch <= 126 && n < maxlen - 1) {
            buf[n++] = (char)ch;

            if (echo == 1)
                putchar(ch);
            else if (echo == 2)
                putchar('*');
        }
    }

    buf[n] = '\0';
    putchar('\n');

    return 0;
}

int get_response(char *buf, int maxlen, unsigned sec)
{
    int i = 0;
    unsigned start = ticks16();

    if (maxlen <= 0)
        return 0;

    while (!elapsed(start, SERIAL_TIMEOUT_TICKS(sec))) {
        if (serial_rx_ready()) {
            unsigned value;
            char c;

            serial_getc(&value);
            c = (char)value;

            if (c == '\r')
                continue;

            if (c == '\n') {
                if (i)
                    break;
                continue;
            }

            if (i < maxlen - 1)
                buf[i++] = c;
        }
    }

    buf[i] = '\0';
    return i;
}

unsigned char saved_ier = 0;
int uart_saved = 0;

/* Restore UART interrupt state on exit; registered once via atexit(). */
void uart_restore(void)
{
    if (!uart_saved || base == 0)
        return;

    outportb(MCR, (unsigned char)(inportb(MCR) | 0x0B));
    outportb(IER, saved_ier);
    uart_saved = 0;
}

/* Remember the current IER, then disable UART interrupts for polling. */
void uart_quiesce(void)
{
    if (uart_saved || base == 0)
        return;

    saved_ier = inportb(IER);
    uart_saved = 1;
    outportb(IER, 0);
    atexit(uart_restore);
}

int hangup(unsigned long baud)
{
    char resp[40];

    if (baud != 0 && !initserial(baud)) {
        puts("Unable to initialize the serial port.");
        return 0;
    }

    puts("\nHanging up modem...");
    flush(2);
    delay(1000);
    putserial("+++");
    delay(1000);
    if(!get_response(resp, sizeof(resp),5)) {
          puts("No response after +++.");
          puts("Modem did not enter command mode.");
          return 0;
    }
    if(rslip_stricmp(resp, "OK") != 0) {
        puts(resp);
        puts("Modem did not enter command mode.");
        return 0;
    }

    putserial("ATH\r");

    if (get_response(resp, sizeof(resp), 5)) {
        if (!rslip_stricmp(resp, "ATH")) {
            if (!get_response(resp, sizeof(resp), 5)) {
                puts("Carrier dropped before modem returned a result.");
                puts("The modem may have hung up successfully.");
                return 1;
            }
        }

        if (!rslip_stricmp(resp, "OK")) {
            puts(resp);
            puts("Modem hung up successfully.");
            return 1;
        }

        if (!rslip_stricmp(resp, "NO CARRIER")) {
            puts(resp);
            puts("Connection terminated successfully.");
            return 1;
        }

        if (!rslip_stricmp(resp, "ERROR")) {
            puts(resp);
            puts("Hang up failed.");
            puts("Possible causes:");
            puts("- Modem not in command mode.");
            puts("- Carrier already lost.");
            puts("- Modem is not responding.");
            return 0;
        }

        puts(resp);
        puts("Unexpected modem response.");
        return 0;
    }

    puts("No response after +++.");
    puts("Modem did not enter command mode.");
    puts("Hangup failed.");
    return 0;
}

void print_build_time(void)
{
    char month_text[4];
    int month, day, year;
    int hour, minute, second;
    int ist_hour, ist_minute;
    int utc_total;
    int utc_day, utc_month, utc_year;
    int dim;
    char *months[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };

    sscanf(__DATE__, "%3s %d %d", month_text, &day, &year);
    sscanf(__TIME__, "%d:%d:%d", &hour, &minute, &second);

    ist_hour = hour;
    ist_minute = minute;

    month = 0;
    while (month < 12 && strcmp(month_text, months[month]) != 0)
        month++;

    if (month >= 12)
        month = 0;
    else
        month++;

    utc_total = hour * 60 + minute - 330;
    utc_day = day;
    utc_month = month;
    utc_year = year;

    if (utc_total < 0) {
        utc_total += 24 * 60;
        utc_day--;

        if (utc_day < 1) {
            utc_month--;
            if (utc_month < 1) {
                utc_month = 12;
                utc_year--;
            }

            dim = 31;
            if (utc_month == 4 || utc_month == 6 ||
                utc_month == 9 || utc_month == 11)
                dim = 30;
            else if (utc_month == 2) {
                if ((utc_year % 4 == 0 && utc_year % 100 != 0) ||
                    (utc_year % 400 == 0))
                    dim = 29;
                else
                    dim = 28;
            }
            utc_day = dim;
        }
    }

    hour = utc_total / 60;
    minute = utc_total % 60;

    printf("Build: %s %02d %04d %02d:%02d:%02d UTC\n",
           months[utc_month - 1], utc_day, utc_year,
           hour, minute, second);
    printf("       %s %02d %04d %02d:%02d:%02d IST\n\n",
           months[month - 1], day, year,
           ist_hour, ist_minute, second);
}



void usage(void)
{
    puts("Usage:");
    puts("  RSLIP COMx baud phone [OPTION]");
    puts("  RSLIP /DIRECT=xxxx baud phone [OPTION]");
    puts("  RSLIP COMx /H");
    puts("  RSLIP /DIRECT=xxxx /H");
    puts("");

    pause_screen();

    puts("Backends:");
    puts("  BIOS        Default. BIOS INT 14h serial I/O.");
    puts("              Serial address comes from the BIOS Data Area (BDA).");
    puts("  /DIRECT=xx  Expert UART mode; xx is the explicit");
    puts("              hexadecimal I/O base supplied by the user.");
    puts("  /UART=xx    Alias for /DIRECT=xx.");
    puts("  /INFO       Display BIOS COM-port numbers and I/O addresses");
    puts("");
    puts("  BIOS mode supports standard BIOS rates through 9600 bps.");
    puts("  DIRECT mode supports high-speed UART rates.");
    puts("              Direct mode uses 115200-baud reference divisors.");
    puts("  DIRECT mode does NOT assume a COM-port address; you must supply it.");

    pause_screen();

    puts("Options:");
    puts("  /TONE        Tone dialing (ATDT, default)");
    puts("  /PULSE       Pulse dialing (ATDP)");
    puts("  /H           Hang up / disconnect the modem");
    puts("  /HANGUP      Alias for /H");
    puts("  /DIRECT=xx   Direct UART access at hexadecimal base xx");
    puts("  /UART=xx     Same as /DIRECT=xx");
    puts("  Options are case-insensitive.");

    pause_screen();

    puts("Arguments:");
    puts("  COMx         Serial port number used by BIOS/diagnostics");
    puts("  baud         BIOS: 110-9600; DIRECT: rates to 115200");
    puts("  phone        Telephone number to dial");

    pause_screen();

    puts("Examples:");
    puts("  RSLIP COM1 2400 5551234");
    puts("  RSLIP COM2 9600 5551234");
    puts("  RSLIP COM2 9600 5551234 /TONE");
    puts("  RSLIP COM3 9600 5551234 /PULSE");
    puts("  RSLIP COM2 /H");
    puts("  RSLIP COM2 /HANGUP");
    puts("");
    puts("High-speed DIRECT examples:");
    puts("  RSLIP /DIRECT=03F8 57600 5551234");
    puts("  RSLIP /DIRECT=03F8 57600 5551234");
    puts("  RSLIP /DIRECT=03F8 115200 5551234 /TONE");
    puts("  RSLIP /DIRECT=02F8 38400 5551234 /PULSE");
    puts("  RSLIP /DIRECT=03F8 /H");
    puts("  RSLIP /DIRECT=03F8 /HANGUP");

    pause_screen();

    puts("Important:");
    puts("  BIOS mode does not assume the traditional COM addresses.");
    puts("  The address is read from the BIOS Data Area (BDA).");
    puts("  In DIRECT mode, the address is explicitly supplied by the user.");
    puts("  DIRECT mode assumes a 115200-baud UART reference clock.");
    puts("  Unusual UART clocks may need different divisors.");
    puts("  Do not use a COM port used by a serial mouse, printer,");
    puts("  terminal, or other serial device.");
    puts("");

    puts("Notes:");
    puts("  BIOS mode is recommended for compatibility, especially");
    puts("  on unusual DOS machines.");
    puts("  DIRECT mode is for high-speed UARTs and users who know");
    puts("  the hardware address.");
    puts("  56000 bps is accepted as an alias for 57600 bps.");
    puts("  /TONE and /PULSE select the modem dialing method.");
    puts("  /H and /HANGUP hang up an active modem connection.");
    puts("  If CTRL+ALT+DEL is pressed while connected, run /H");
    puts("  before reconnecting if necessary.");
}

int main(int argc, char *argv[])
{
    int r;
    int argi;
    int positional = 0;
    int direct_seen = 0;
    int direct_result;
    unsigned direct_base = 0;
    unsigned long baud;
    char *phone = 0;
    char username[64];
    char password[64];
    
    printf("\n%s %s\n", PROGRAM_NAME, VERSION);
    puts("Hayes-Compatible SLIP Dialer for DOS");
    puts("Copyright (C) 2026 Aniruddha Ghosh");
    printf("GitHub: %s\n", "https://github.com/AGhosh2020");
    puts("Licensed under the GNU GPL v3");
    puts("Developed with assistance from AI.");
    print_build_time();

    /* No arguments: display usage instructions. */
    if (argc < 2) {
        usage();
        return 1;
    }
    
    /* Display BIOS COM-port information. */
    if (argc == 2 && !rslip_stricmp(argv[1], "/INFO")) {
        print_serial_info();
        return 0;
    }
    
    /* Determine backend from the first argument. */
    direct_result = parse_direct_option(argv[1], &direct_base);
    if (direct_result == 1) {
    /* DIRECT mode: no COM port required. */
        direct_seen = 1;
        backend = BACKEND_DIRECT;
        base = direct_base;
    }
    else if (direct_result < 0) {
        puts("Invalid DIRECT/UART option.");
        puts("Use /DIRECT=03F8.");
        return 1;
    }
    else {
        /* BIOS mode: COM port required. */
        if (!setport(argv[1])) {
            printf("Invalid serial port: %s\n", argv[1]);
            return 1;
        }
    }

    /* Parse backend and dialing options first. */
    for (argi = 2; argi < argc; argi++) {
        direct_result = parse_direct_option(argv[argi], &direct_base);
        
        if (direct_result != 0) {
             puts("DIRECT/UART address must be the first argument.");
             puts("Example: RSLIP /DIRECT=03F8 57600 123456789");
             return 1;
        }
        
        else if (!rslip_stricmp(argv[argi], "/BIOS")) {
            if (direct_seen) {
                puts("/BIOS and /DIRECT cannot be used together.");
                return 1;
            }
            backend = BACKEND_BIOS;
        }

        else if (!rslip_stricmp(argv[argi], "/PULSE")) {
            pulse_dial = 1;
        }
        else if (!rslip_stricmp(argv[argi], "/TONE")) {
            pulse_dial = 0;
        }
    }

    if (direct_seen) {
        backend = BACKEND_DIRECT;
        base = direct_base;
    }
    
    else if (base == 0) {
        puts("The BIOS reports no I/O address for this COM port.");
        puts("For unusual hardware, use DIRECT mode with");
        puts("an explicit /DIRECT=xxxx address.");
        return 1;
    }

    /* Hang-up mode: BIOS uses COMx; DIRECT uses /DIRECT=xxxx. */    

    if (backend == BACKEND_DIRECT &&
            argc == 3 &&
            (!rslip_stricmp(argv[2], "/H") ||
                !rslip_stricmp(argv[2], "/HANGUP"))) {


            if (!uart_exists_direct()) {
                puts("No UART detected at the specified address.");
                return 1;
            }

            uart_quiesce(); 
            return hangup(0);
    }

    if (backend == BACKEND_BIOS && argc == 3) {
        if (!rslip_stricmp(argv[2], "/H") ||
            !rslip_stricmp(argv[2], "/HANGUP")) {
            /* Hang-up always uses the BIOS serial interface.  The user does
             * not need to specify the connection baud rate. */
            backend = BACKEND_BIOS;
            base = bios_serial_base(port);

            if (base == 0) {
                puts("The BIOS reports no I/O address for this COM port.");
                return 1;
            }

            printf("COM%d: BIOS address 0x%X\n", port, base);
            uart_quiesce(); 
            return hangup(0);
        }
    }

    /* Normal connect: COMx baud phone [user] [password] [options]. */
    if (argc < 4) {
        usage();
        return 1;
    }

    baud = normalize_baud(atol(argv[2]));

    /* Validate the selected backend's baud range. */
    if (backend == BACKEND_BIOS) {
        if (baud_code(baud) < 0) {
            printf("Unsupported BIOS baud rate: %lu bps.\n", baud);
            puts("Use 110, 150, 300, 600, 1200, 2400, 4800 or 9600.");
            puts("For higher rates, use /DIRECT=xxxx with");
            puts("an explicit UART base address.");
            return 1;
        }
    }
    else {
        if (!baud || baud > UART_CLOCK || UART_CLOCK % baud) {
            printf("Unsupported DIRECT baud rate: %lu bps.\n", baud);
            puts("Use a rate with an exact 115200-baud reference divisor, e.g.:");
            puts("    300, 600, 1200, 2400, 4800, 9600, 14400,");
            puts("    19200, 28800, 38400, 57600, 115200.");
            return 1;
        }
    }


    /* Parse phone number and dialing options. */
    for (argi = 3; argi < argc; argi++) { 
        if (!rslip_stricmp(argv[argi], "/PULSE")) {
            pulse_dial = 1;
        }
        else if (!rslip_stricmp(argv[argi], "/TONE")) {
            pulse_dial = 0;
        }
        else if (parse_direct_option(argv[argi], &direct_base) != 0 ||
                !rslip_stricmp(argv[argi], "/BIOS")) {
            /* Already handled during the first option pass. */
        }
        else {
            if (positional == 0)
                phone = argv[argi];
            else {
                puts("Too many positional arguments.");
                usage();
                return 1;
            }

            positional++;
        }
    }

    if (!phone || !*phone) {
        usage();
        return 1;
    }


    if (backend == BACKEND_DIRECT) {
        if (!direct_seen) {
            puts("DIRECT mode requires an explicit UART base address.");
            puts("Example: /DIRECT=03F8");
            return 1;
        }

        printf("DIRECT UART base 0x%X, %lu bps, 8N1\n", base, baud);

        if (!uart_exists_direct()) {
            printf("No UART detected at I/O base 0x%X.\n", base);
            return 1;
        }
    }
    else {
        printf("COM%d: BIOS address 0x%X, %lu bps, 8N1\n",
               port, base, baud);
    }

    uart_quiesce();
    printf("Serial backend: %s\n",
           backend == BACKEND_DIRECT ? "DIRECT UART" : "BIOS INT 14h");
    printf("Dial mode : %s (%s)\n\n",
           pulse_dial ? "PULSE" : "TONE",
           pulse_dial ? "ATDP" : "ATDT");

    if (!initserial(baud)) {
        puts("Unable to initialize the serial port.");
        if (backend == BACKEND_DIRECT) {
            puts("DIRECT mode assumes a 115200-baud UART clock.");
            puts("Verify the hardware clock if the rate is incorrect.");
        }    
        return 1;
    }

    flush(2);

    puts(">> AT");
    putserial("AT\r");
    r = waitfor("OK", 5, 1);

    if (r != 1) {
        puts("No response to AT command.");
        puts("WARNING:");
        puts("Make sure this COM port is connected to a modem.");
        puts("Do NOT select a COM port used by a serial mouse or another serial peripheral.");
        puts("Possible causes:");
        puts("- Wrong COM port or UART base address.");
        puts("- Device is not a Hayes-compatible modem.");
        puts("- Modem is already connected (data mode).");
        puts("- Another program or driver is using the COM port.");
        return 2;
    }

    puts(">> ATZ");
    putserial("ATZ\r");
    r = waitfor("OK", 10, 1);

    if (r != 1) {
        puts("\nTimed out waiting for OK after ATZ.");
        return 3;
    }

    if (pulse_dial) {
        printf(">> ATDP%s\n", phone);
        putserial("ATDP");
    }
    else {
        printf(">> ATDT%s\n", phone);
        putserial("ATDT");
    }

    putserial(phone);
    putserial("\r");

    r = waitfor("CONNECT", 60, 1);
    if (r != 1) {
        puts("\nFailed to establish SLIP connection.");
        return 4;
    }

  
    /* Wait for a remote login prompt before requesting credentials. */
    puts("Waiting for login prompt...");

    r = waitfor("LOGIN:", 15, 1);

    if (r != 1)
        r = waitfor("USERNAME:", 15, 1);

    if (r == 1) {
        printf("\nUsername: ");
        
        if (!read_console_line(username, sizeof(username), 1, 60)) {
            puts("Username input timed out.");
            puts("Aborting connection...");
            hangup(0);
            return 1;
        }
        
        putserial(username);
        putserial("\r");

        puts("\nUsername sent.");

        /* Request a password only if the server asks for one. */
        puts("Waiting for password prompt...");

        r = waitfor("PASSWORD:", 15, 0);

        if (r == -2) {
            puts("\nServer rejected the username.");
            hangup(0);
            return 5;
        }

        if (r == 1) {
            printf("\nPassword: ");

            /* Echo asterisks instead of the actual password. */
            if (!read_console_line(password, sizeof(password), 2, 60)) {
                puts("Password input timed out.");
                puts("Aborting connection...");
                hangup(0);
                return 1;
            }

            putserial(password);
            putserial("\r");
            puts("Password sent.");
            
            r = waitfor("SLIP SESSION STARTING", 5, 1);

            if (r == -2) {
                puts("\nLogin rejected: invalid username or password.");
                hangup(0);
                return 5;
            }

            if (r == 1) {
                puts("\nServer accepted the login.");
            }
            else {
                puts("\nAuthentication result not confirmed.");
                hangup(0);
                return 5;
            }
            
        }

        
        
        else {
            puts("No password prompt; password was not requested.");
        }
    
    }
    else {
        puts("No login prompt; credentials were not requested.");
    } 


    puts("SLIP link established.");
    
    if (backend == BACKEND_DIRECT)
        printf("\nUART at 0x%X left open for the SLIP driver.\n", base);
    else
        printf("\nCOM%d left open for the SLIP driver.\n", port);
    
    return 0;
}
