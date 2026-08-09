#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos.h>
#include <ctype.h>

#define PROGRAM_NAME "RetroSLIP"
#define PROGRAM_SHORT_NAME "RSLIP"
#define VERSION "v1.00"

#define COM1 0x3F8
#define COM2 0x2F8
#define COM3 0x3E8
#define COM4 0x2E8

#define DATA (base+0)
#define IER  (base+1)
#define FCR  (base+2)
#define LCR  (base+3)
#define MCR  (base+4)
#define LSR  (base+5)
#define MSR  (base+6)
#define SCR  (base+7)
#define CLOCK 115200UL

unsigned base;
int port = 1;

unsigned long ticks()
{
    return *(unsigned long far *)MK_FP(0x40,0x6C);
}

int setport(char *s)
{
    if (!strcmp(s,"COM1") || !strcmp(s,"com1") || !strcmp(s,"1")) {
        base=COM1; 
        port=1;
        return 1;
    }
    else if (!strcmp(s,"COM2") || !strcmp(s,"com2") || !strcmp(s,"2")) {
        base=COM2; 
        port=2;
        return 1;
    }
    else if(!strcmp(s,"COM3") || !strcmp(s,"com3") || !strcmp(s,"3")) {
        base=COM3; 
        port=3;
        return 1;
    }
    else if(!strcmp(s,"COM4") || !strcmp(s,"com4") || !strcmp(s,"4")) {
        base=COM4; 
        port=4;
        return 1;
    }
    return 0;
}

int inituart(unsigned long baud)
{
    unsigned long d;
    if (!baud || baud>CLOCK || CLOCK%baud){ 
        return 0;
    }
    d=CLOCK/baud;
    if (!d || d>65535UL){ 
        return 0;
    }
    outportb(IER,0);
    outportb(LCR,0x80);
    outportb(DATA,(unsigned char)d);
    outportb(IER,(unsigned char)(d>>8));
    outportb(LCR,3);                 /* 8N1 */
    outportb(FCR,0xC7);              /* 16550 FIFO, safe on 8250 */
    outportb(MCR,0x0B);              /* DTR, RTS, OUT2 */
    return 1;
}

int uart_exist(void)
{
        /* Modern UART (16450/16550+) */
        outportb(SCR,0x55);
        if(inportb(SCR)==0x55){
          outportb(SCR,0xAA);
          if(inportb(SCR)==0xAA){
                return 1;
          }
        }
        /* Old 8250 UART */ 
        return uart_exists_8250();
}

int uart_exists_8250(void)
{
    unsigned char saved_ier;
    saved_ier = inportb(IER);
    outportb(IER,0x00);
    if(inportb(IER)!=0x00){
        return 0;
    }
    outportb(IER, 0x0F);
    if(inportb(IER)!=0x0F){
        outportb(IER, saved_ier);
        return 0;
    }
    outportb(IER, saved_ier);
    return 1;
}

void flush(unsigned sec)
{
    unsigned long end = ticks() + (unsigned long)sec * 18UL;
    while((long)(end-ticks())>0L){
        if (inportb(LSR)&1){
           (void)inportb(DATA);
        }
    }
}

void putserial(char *s)
{
    while (*s) {
        if(!wait_tx_ready(2)) {
           printf("\nTransmit timeout.\n");
           return;
        }
        outportb(DATA,*s++);      
    }
   
}

int wait_tx_ready(unsigned sec)
{
        unsigned long end = ticks() + (unsigned long)sec * 10UL;
        while((long)(end-ticks())>0L){
                if(inportb(LSR)&0x20){
                        return 1;
                }
        }
        return 0;
}

int waitfor(char *want, unsigned sec)
{
        char line[128],c;
        unsigned n=0;
        unsigned long end=ticks()+(unsigned long)sec*18UL;
        line[0]=0;
        while ((long)(end-ticks())>0L) {
            if (inportb(LSR)&1) {
                c=(char)inportb(DATA);
                putchar(c);
                if (c=='\r' || c=='\n') {
                    if (n) {
                        line[n]=0;
                        if (strstr(line,want)){ 
                          return 1;
                        }
                        if (strstr(line,"BUSY") || strstr(line,"NO CARRIER") ||
                            strstr(line,"NO ANSWER") || strstr(line,"ERROR")){ 
                            return -1;
                        }
                        n=0; 
                        line[0]=0;
                    }
                }
                else if(n<127) { 
                  line[n++]=(char)toupper((unsigned char)c);
                }   
                
            }
        }
        return 0;
}

int get_response(char *buf, int maxlen, unsigned sec)
{
        int i = 0;
        unsigned long end = ticks() + (unsigned long)sec*18UL;
        while((long)(end-ticks())>0L){
               if(inportb(LSR) & 1){
                  
                  char c = inportb(DATA);
                  if(c=='\r'){
                        continue;
                  }
                  if(c=='\n'){
                        if(i)
                        {
                            break;
                        }
                        continue;
                  }
                  if(i<maxlen-1){
                        buf[i++] = c;
                  }
                
               }
               
        }
        buf[i]='\0';
        return i;

}

int hangup(unsigned long baud) 
{
   char resp[40];
   if(!inituart(baud)){
        printf("Unable to initialize UART.\n");
        return 0;
   }
   printf("\nHanging up modem...\n"); 
   flush(2);
   delay(1000); /* Guard time before */
   putserial("+++");
   delay(1000); /* Guard Time after */
   flush(2);
   
   putserial("ATH\r");
   
   if(get_response(resp,sizeof(resp),5)){
        if(!strcmp(resp, "ATH")){
           if(!get_response(resp,sizeof(resp),5)){
             printf("Carrier dropped before modem returned a result.\n"); 
             printf("The modem may have hung up successfully.\n");
             return 1;
           }
        }               
        if(!strcmp(resp,"OK")){
            printf("%s\n", resp);
            printf("Modem hung up sucessfully.\n");
            return 1;
        }
        if(!strcmp(resp, "NO CARRIER")){
           printf("%s\n", resp);
           printf("Connection terminated successfully.\n"); 
           return 1;
        }
        if(!strcmp(resp, "ERROR")){
            printf("%s\n", resp);
            printf("Hang up Failed.\n");
            printf("Possible causes:\n");
            printf("Modem not in command mode.\n");
            printf("- Carrier already lost.\n");
            printf("- Modem is not responding.\n");           
            return 0;
        }
        printf("%s\n", resp);
        printf("Unexcepted modem response.\n");
        return 0;
   }
}
/* 56000 isn't a standard PC UART baud rate; map it to 57600 */
unsigned long normalize_baud(unsigned long baud)
{
    if (baud == 56000) {
        printf("56000 bps requested; using 57600 bps (nearest supported UART rate).\n");
        return 57600;
    }
    return baud;
}

#define IST_OFFSET_MINUTES 330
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

    /* __DATE__ and __TIME__ are the compiler's local (IST) build time. */
    sscanf(__DATE__, "%3s %d %d", month_text, &day, &year);
    sscanf(__TIME__, "%d:%d:%d", &hour, &minute, &second);
    ist_hour = hour;
    ist_minute = minute;

    month = 0;
    while (month < 12 && strcmp(month_text, months[month]) != 0) {
        month++;
    }
    month++; /* 1-12 */

    /* Convert IST (UTC+05:30) to UTC. */
    utc_total = hour * 60 + minute - IST_OFFSET_MINUTES;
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
                utc_month == 9 || utc_month == 11) {
                dim = 30;
            }
            else if (utc_month == 2) {
                if ((utc_year % 4 == 0 && utc_year % 100 != 0) ||
                    (utc_year % 400 == 0)) {
                    dim = 29;
                }
                else {
                    dim = 28;
                }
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

void pause_screen(void)
{
   printf("\n-- More -- Press any key...\n");
   getch();
   printf("\n");
}

void usage()
{
    printf("Usage:\n");
    printf("  %s COM1|COM2|COM3|COM4 baud phone [user] [password]\n",
              PROGRAM_SHORT_NAME);
    printf("  %s COM1|COM2|COM3|COM4 baud /H\n", PROGRAM_SHORT_NAME);
    printf("  %s COM1|COM2|COM3|COM4 baud /HANGUP\n\n", PROGRAM_SHORT_NAME);

    printf("Arguments:\n");
    printf("  COMx        Serial port (COM1-COM4)\n");
    printf("  baud        Baud rate (300-115200; 56000 maps to 57600)\n");
    printf("  phone       Telephone number to dial\n");
    printf("  user        Login username (optional)\n");
    printf("  password    Login password (optional)\n\n");

    pause_screen();

    printf("Examples:\n");
    printf("  %s COM1 2400 5551234\n", PROGRAM_SHORT_NAME);
    printf("  %s COM2 9600 5551234 user password\n", PROGRAM_SHORT_NAME);
    printf("  %s COM3 28800 18005551234\n", PROGRAM_SHORT_NAME);
    printf("  %s COM2 56000 5551234\n", PROGRAM_SHORT_NAME);
    printf("  %s COM2 56000 /H\n", PROGRAM_SHORT_NAME);
    printf("  %s COM4 115200 /HANGUP\n\n", PROGRAM_SHORT_NAME);

    printf("WARNING:\n");
    printf(" Do not use a COM port used by a serial mouse\n");
    printf(" or another serial device, such as a serial printer,\n");
    printf(" serial terminal or other serial peripheral.\n");
    printf(" Doing so may cause device malfunction or strange behavior.\n\n");

    printf("Notes:\n");
    printf(" 56000 bps is accepted and internally uses the standard UART rate of 57600 bps.\n");
    printf(" /H and /HANGUP hang up an active modem connection.\n");
    printf(" You must specify the correct COM port and baud rate.\n\n");

    printf(" If CTRL+ALT+DEL is pressed while a modem connection is active\n");
    printf(" the modem may remain connected. Run /H or /HANGUP before.\n");
    printf(" reconnecting. In most cases this will successfully disconnect\n");
    printf(" the modem allow you to reconnect normally. If it does not, \n");
    printf(" a hard reset may be required.\n\n");

}


main(int argc, char *argv[])
{                                                     
    int r;
    unsigned long baud;
    char *phone,*user=0,*pass=0;
    
    printf("%s %s\n", PROGRAM_NAME, VERSION);                              
    printf("Hayes-Compatible SLIP Dialer for MS-DOS\n\n");
    printf("Copyright (C) 2026 Aniruddha Ghosh\n");
    printf("GitHub: https://github.com/AGhosh2020\n");    
    printf("Licensed under the GNU GPL v3\n");
    printf("Developed with assistance from AI.\n");
    print_build_time();
    
    /* Hang up mode or Usage Mode */       
    if(argc == 4 && (!strcmp(argv[3], "/H") || !strcmp(argv[3], "/HANGUP"))){
        if (!setport(argv[1])) {
           usage(); 
           return 1;
        }
        baud = normalize_baud(atol(argv[2]));
        return hangup(baud);
    }

    /* Normal connect */
    if(argc<4 || argc>6 || !setport(argv[1])) {
        usage();
        return 1;
    }

    baud = normalize_baud(atol(argv[2]));

    phone=argv[3];
    
    if (argc>4) { 
        user=argv[4];
    }
    if (argc>5) { 
        pass=argv[5];
    }
    if (user && !*user) { 
        user=0;      /* allows \"\" as username placeholder */
    }
    
    printf("\nCOM%d: (0x%X) %lu bps, 8N1\n\n",port,base,baud);
    
    /* Verify UART exist */
    if(!uart_exist()){
        printf("No UART detected at COM%d (0x%X).\n",port,base);
        return 1;
    }
    
    /* Initialize UART */
    if (!inituart(baud)) {
        printf("Unsupported baud rate: %lu bps.\n",baud); 
        printf("Use a standard UART baud rate (300-115200), e.g.:\n");
        printf("    300, 1200, 2400, 4800, 9600,\n");
        printf("    19200, 28800, 38400, 56000, 57600,\n");
        printf("    115200.\n");
        return 1;
    }

    flush(2);

    /* Check if modem responds */
    printf(">> AT\n");
    putserial("AT\r");

    r = waitfor("OK", 5);

    if(r!=1){
       printf("\nNo response to AT command.\n"); 
       printf("\nWARNING:\n");
       printf("Make sure this COM port is connected to a modem.\n");
       printf("Do NOT select a COM port used by a serial device,\n");
       printf("such as a serial mouse or another serial peripheral.\n");
       printf("Doing so may cause device malfunction or strange behavior.\n\n");
       
       printf("Possible causes:\n");
       printf("- Wrong COM port.\n");
       printf("- Device is not a Hayes-compatible modem.\n");
       printf("- Modem is already connected (data mode).\n");
       printf("- Another program or driver is using the COM port.\n");
       return 2;
    }
    /* Reset modem */
    printf(">> ATZ\n"); 
    putserial("ATZ\r");
    r=waitfor("OK",10);
    if (r!=1) { 
       printf("\nTimed out waiting for OK after ATZ.\n");
       return 3; 
    }
    /* Dial */
    printf(">> ATDT%s\n",phone);
    putserial("ATDT"); 
    putserial(phone); 
    putserial("\r");
    r=waitfor("CONNECT",60);
    if (r!=1) { 
       printf("\nFailed to establish SLIP connection.\n");  
       return 4;
    }

    if (user) {
        printf("\nWaiting for login prompt...\n");
        r=waitfor("LOGIN:",15);
        if (!r) r=waitfor("USERNAME:",15);
        if (r==1) { 
          putserial(user); 
          putserial("\r"); 
          printf("\nUsername sent.\n"); 
        }
        else {
          printf("\nNo login prompt; username was not sent.\n");
        }
    }
    if (pass) {
        printf("\nWaiting for password prompt...\n");
        r=waitfor("PASSWORD:",15);
        if (r==1) { 
          putserial(pass); 
          putserial("\r"); 
          printf("\nPassword sent.\n"); 
        }
        else {
          printf("\nNo password prompt; password was not sent.\n");
        }
    }
    printf("SLIP link established.\nCOM%d left open for the SLIP driver.\n",port);
    return 0;
}
     
