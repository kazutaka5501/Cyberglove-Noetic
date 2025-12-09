/***************************************************************************
 *   Copyright (C) 2014 by Nestor Garcia Hidalgo                           *
 *   nestor.garcia.hidalgo@upc.edu                                         *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/


#include "serial_glove.h"


//reads n bytes from glove
//first two read characters will be 'G' and ' '
int cgRead(Cyberglove *glove, unsigned char *msg, int n) {
    int i = 0;
    int res = 0;
    int remain = n;

    do {
        res = read(glove->serial_port_fd,&msg[i],remain);
        if (res > 0) {
            remain -= res;
            i += res;
        }

        if (res < 0) {
            error(1,errno,"Glove could'nt be read");
        }
        if (res == 0) {
            tcsetattr(glove->serial_port_fd,TCSANOW,&glove->termios_save);

            return (1);
        }

        if (remain) {
            usleep (remain * 500); //wait for more characters to appear on the port
        }
    } while (remain);

    return (remain != 0);
}


//writes n bytes to glove
void  cgWrite(Cyberglove *glove, char *msg, int n) {
    int i;
    for (i = 0; i < n; i++) {
        write(glove->serial_port_fd,&msg[i], 1);
    }
}


//reads the position values from the glove
void cgReadValues(Cyberglove *glove, double *dest) {
restart:
    tcflush(glove->serial_port_fd, TCIFLUSH);
    tcflush(glove->serial_port_fd, TCOFLUSH);
    cgWrite(glove, "G", 1);
    int i;
    unsigned char ch[GLOVE_SIZE+2]={0};//assign 0 to the first char

    usleep(GLOVE_SIZE*10);

    if (cgRead(glove, ch, GLOVE_SIZE+2)) {
        //error(0,0,"serial port timeout");
        goto restart;
    }

    if (ch[0]!='G') {
        error(0,0,"NO G");
        goto restart;
    }

    // if any of the values are zero restart read as not considered reliable
    for (i = 0; i < GLOVE_SIZE; i++) {
        if (ch[i+1] == 0) {
            error(0,0,"Restart %d!",i);
            goto restart;
        }
    }

    for (i = 0; i < GLOVE_SIZE; i++) {
        dest[i] = (ch[i+1]-1.0)/254.0;
    }
}


//reads the button value from the glove
int cgReadButtonValue(Cyberglove *glove) {
restartButtonRead:
    tcflush(glove->serial_port_fd,TCIFLUSH);
    tcflush(glove->serial_port_fd,TCOFLUSH);
    cgWrite(glove,"?W",2);
    unsigned char ch[3]={0};//assign 0 to the first char

    usleep(GLOVE_SIZE*10);

    if (cgRead(glove, ch, 3)) {
        goto restartButtonRead;
    }

    return (ch[2]);
}


//initializes glove
Cyberglove *cgInitialize(const char* tty, int baud) {
    int speed;
    switch (baud) {
    case 300:
        speed = B300;
        break;
    case 1200:
        speed = B1200;
        break;
    case 9600:
        speed = B9600;
        break;
    case 38400:
        speed = B38400;
        break;
    case 57600:
        speed = B57600;
        break;
    case 115200:
        speed = B115200;
        break;
    default:
        return NULL;
        break;
    }

    char *cstr_tty = (char*) malloc(strlen(tty) + 1);
    strcpy(cstr_tty, tty);
    struct termios termios_p;

    int serial_port_fd = open(cstr_tty,O_RDWR | O_NOCTTY);
    free(cstr_tty);
    if (serial_port_fd < 0) {
        printf("Cyberglove could'nt be opened at port %s\n",tty);
        error(1, errno, "can't open serial port! maybe run as root...");

        return (NULL);
    }

    // get attributes associated with the serial port
    tcgetattr(serial_port_fd,&termios_p);

    termios_p.c_ispeed = speed;
    termios_p.c_ospeed = speed;
    termios_p.c_cflag = speed;
    termios_p.c_cflag |= CS8;
    termios_p.c_cflag |= CREAD;
    termios_p.c_iflag = IGNPAR | IGNBRK;
    termios_p.c_cflag |= CLOCAL;
    termios_p.c_oflag = 0;
    termios_p.c_lflag = 0; // NOT in canonical mode
    termios_p.c_cc[VTIME] = 1; //5; // half a second timeout
    termios_p.c_cc[VMIN] = 0;  // select timeout mode

    Cyberglove *glove;
    glove = (Cyberglove*) malloc(sizeof(Cyberglove));
    glove->serial_port_fd = serial_port_fd;
    memcpy(&glove->termios_save, &termios_p, sizeof(struct termios));

    tcsetattr(serial_port_fd, TCSANOW, &termios_p);
    tcflush(serial_port_fd, TCOFLUSH);
    tcflush(serial_port_fd, TCIFLUSH);

    sleep(1);

    return(glove);
}


//closes glove
void cgClose(Cyberglove *glove) {
    close(glove->serial_port_fd);

    free(glove);
}
