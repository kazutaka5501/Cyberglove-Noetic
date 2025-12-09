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


#ifndef STR_CONVERT_H
#define STR_CONVERT_H


#include <sstream>
#include <cstdlib>


//converts a string to an array of doubles
//tries to read 'num_to_read' numbers, if succeed and there are no more
//numbers to read, returns true
inline bool to_double(std::string str, double *arr, int num_to_read = 1) {
    std::istringstream strs(str);
    int chars_to_read = strs.str().size();
    int num_read = 0;
    while (chars_to_read > 0 && num_read < num_to_read) {
        getline(strs,str,' ');
        if (str.size() > 0) {
                arr[num_read] = atof(str.c_str());
                num_read++;
        }
        chars_to_read -= str.size() + 1;
    }

    return (num_read == num_to_read && chars_to_read == -1);
}


//converts an array of 'n' doubles to a string
//leaving a blank space between numbers
inline std::string to_string(double *arr, int n = 1) {
    std::stringstream strs;
    for (int i = 0; i < n; i++) {
        strs << arr[i];
        if (i < (n-1)) {
            strs << " ";
        }
    }

    return (strs.str());
}


//converts an array of 'n' floats to a string
//leaving a blank space between numbers
inline std::string to_string(float *arr, int n = 1) {
    std::stringstream strs;
    for (int i = 0; i < n; i++) {
        strs << arr[i];
        if (i < (n-1)) {
            strs << " ";
        }
    }

    return (strs.str());
}


//converts an array of 'n' ints to a string
//leaving a blank space between numbers
inline std::string to_string(int *arr, int n = 1) {
    std::stringstream strs;
    for (int i = 0; i < n; i++) {
        strs << arr[i];
        if (i < (n-1)) {
            strs << " ";
        }
    }

    return (strs.str());
}


//converts a double to a string
inline std::string to_string(double x) {
    std::stringstream strs;
    strs << x;

    return (strs.str());
}


//converts a float to a string
inline std::string to_string(float x) {
    std::stringstream strs;
    strs << x;

    return (strs.str());
}


//converts an int to a string
inline std::string to_string(int x) {
    std::stringstream strs;
    strs << x;

    return (strs.str());
}


#endif
