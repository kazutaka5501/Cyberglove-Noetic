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


#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdio.h>
#include <termios.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>


//number of sensors in the glove
#define GLOVE_SIZE 22


//struct where data needed to communicate with Cyberglove is saved
typedef struct {
    struct termios termios_save;
    int serial_port_fd;
} Cyberglove;


//initializes glove
Cyberglove *cgInitialize(const char *tty, int baud);

//reads the position values from the glove
void cgReadValues(Cyberglove *glove, double *dest);

//reads the button value from the glove
int cgReadButtonValue(Cyberglove *glove);

//closes glove
void cgClose(Cyberglove *glove);


#ifdef __cplusplus
}
#endif
