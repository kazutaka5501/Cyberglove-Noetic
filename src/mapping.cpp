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


#include "mapping.h"
#include <ros/ros.h>


#define INDEX true
#define RING false
#define PI 3.141592654
#define ALPHA 5.0/180.0*PI

//intializes calibration variables from given file
bool Mapping::init(string calib_file, string side){
    xml_document calib;
    xml_parse_result result = calib.load_file(calib_file.c_str());

    //load calib file
    if (result) {//if calib file could be loaded
        //load information and update variables' values
        is_ok = true;
        xml_node glove;
        glove = calib.find_child_by_attribute("cyberglove","side",side.c_str());
        if (!glove) {
            is_ok = false;
            ROS_ERROR("Cyberglove node could'nt be found");
            return false;
        }

        string joint_name[19] = {"ThuRot","ThuMPJ","ThuIJ","ThuAb","IndMPJ",
                                 "IndPIJ","IndDIJ","MidMPJ","MidPIJ",
                                 "MidDIJ","Mid-Ind","RinMPJ","RinPIJ",
                                 "RinDIJ","Rin-Mid","PinMPJ","PinPIJ",
                                 "PinDIJ","Pin-Rin"};

        for (int i = 0; i < 19; i++) {
            read_joint(&glove,joint_name[i],&offset[i],&gain[i][0]);
        }

        low[0] = -0.47;
        low[1] = -0.196;
        low[2] = -0.174;
        low[3] = -0.227;
        low[4] = -0.47;
        low[5] = -0.196;
        low[6] = -0.174;
        low[7] = -0.227;
        low[8] = -0.47;
        low[9] = -0.196;
        low[10] = -0.174;
        low[11] = -0.227;
        low[12] = 0.263;
        low[13] = -0.105;
        low[14] = -0.189;
        low[15] = -0.162;

        high[0] = 0.47;
        high[1] = 1.61;
        high[2] = 1.709;
        high[3] = 1.618;
        high[4] = 0.47;
        high[5] = 1.61;
        high[6] = 1.709;
        high[7] = 1.618;
        high[8] = 0.47;
        high[9] = 1.61;
        high[10] = 1.709;
        high[11] = 1.618;
        high[12] = 1.396;
        high[13] = 1.163;
        high[14] = 1.644;
        high[15] = 1.719;

        if (side == "right") {
            isRight = true;
        } else {
            isRight = false;
        }
    } else {//if calib file couldn't be loaded
        is_ok = false;
        ROS_ERROR("Calibration file %s couldn't be loaded: %s",calib_file.c_str(),result.description());
    }

    return (is_ok);
}


//calculates calibrated values
void Mapping::calibrate(double *raw, double *calib) {
    double values [19];
    for (int i = 0; i < 19; ++i) {
        values[i] = offset[i];
        for (int j = 0; j < 19; ++j) {
            values[i] += gain[i][j]*raw[j];
        }
    }

//    calib[0] = abduction(values,INDEX);
//    calib[1] = values[4];
//    calib[2] = values[5];
//    calib[3] = values[6];
//    calib[4] = 0.0;
//    calib[5] = values[7];
//    calib[6] = values[8];
//    calib[7] = values[9];
//    calib[8] = abduction(values,RING);
//    calib[9] = values[11];
//    calib[10] = values[12];
//    calib[11] = values[13];

//    calib[12] = -0.06088
//		+0.54948*values[0]
//		+0.94190*values[1]
//		+0.16748*values[3]
//		-0.37260*values[0]*values[1]
//		+0.16692*values[0]*values[3]
//		-0.21390*values[1]*values[3]
//		-0.02720*values[0]*values[1]*values[3];
    
//    calib[13] = +0.1981
//		+0.1440*values[0]
//		-1.1230*values[1]
//		-0.0056*values[3]
//		+0.5393*values[0]*values[1]
//		-0.5203*values[0]*values[3]
//		+1.1382*values[1]*values[3]
//		+0.2063*values[0]*values[1]*values[3];

//    calib[14] = +1.8698
//		+0.5680*values[0]
//		-2.6535*values[1]
//		-1.0534*values[3]
//		+1.3425*values[0]*values[1]
//		-0.3532*values[0]*values[3]
//		+2.0666*values[1]*values[3]
//		-0.7505*values[0]*values[1]*values[3];
    
//    calib[15] = values[2];

    calib[0] = 0.15*abduction(values,INDEX);
    calib[1] = 8.0*values[4];
    //calib[1] = 0.7*values[4];
    calib[2] = 2.0*values[5];
    calib[3] = 3.5*values[6];
    calib[4] = 0.0;
    calib[5] = 0.4*values[7];
    //calib[5] = 6.2*values[7];
    calib[6] = 1.2*values[8];
    calib[7] = 1.5*values[9];
    calib[8] = 0.05*abduction(values,RING);
    calib[9] = values[11];
    calib[10] = values[12];
    calib[11] = 1.5*values[13];

 //   calib[12] = -0.26088
 //               +0.24*values[0]
 //               +0.2190*values[1]
 //               +0.4748*values[3]
 //               -1.37260*values[0]*values[1]
 //               +0.4692*values[0]*values[3]
 //               -0.21390*values[1]*values[3]
 //               -0.02720*values[0]*values[1]*values[3];

    calib[12] = 1.2*values[0];

//    calib[13] = +0.1981
//                +0.440*values[0]
//                -1.1230*values[1]
//                -0.2056*values[3]
//                +0.393*values[0]*values[1]
//                -0.203*values[0]*values[3]
//                +0.5382*values[1]*values[3]
//                +0.2063*values[0]*values[1]*values[3];

    calib[13] = 2.0*values[1];


    calib[14] = +1.8698
                +0.80*values[0]
                -2.6535*values[1]
                -1.0534*values[3]
                +1.3425*values[0]*values[1]
                -0.3532*values[0]*values[3]
                +2.0666*values[1]*values[3]
                -0.7505*values[0]*values[1]*values[3];

//    calib[14] = values[3];
    calib[15] = 1.5*values[2];
    for (int i = 0; i < 16; ++i) {
        calib[i] = max(min(calib[i],high[i]),low[i]);
    }
}


//reads joint offset and gain values
bool Mapping::read_joint(xml_node *node, string joint_name,
                         double *offset,double *gain) {
    bool read_ok = true;

    if (node->find_child_by_attribute("joint","name",joint_name.c_str()).
            child("calib").attribute("offset")) {
        *offset = node->find_child_by_attribute
                ("joint","name",joint_name.c_str()).child("calib").
                attribute("offset").as_double();
    } else {
        read_ok = false;
        ROS_ERROR("Offset value from %s couldn't be read",joint_name.c_str());
    }

    if (node->find_child_by_attribute("joint","name",joint_name.c_str()).
            child("calib").attribute("gain")) {
        string tmp = node->find_child_by_attribute
                ("joint","name",joint_name.c_str()).child("calib").
                attribute("gain").as_string();

        if (!to_double(tmp, gain, 22)) {
            read_ok = false;
            ROS_ERROR("Gain values from %s couldn't be read",joint_name.c_str());
        }
    } else {
        read_ok = false;
        ROS_ERROR("Gain values from %s couldn't be read",joint_name.c_str());
    }

    is_ok &= read_ok;
    return (read_ok);
}


double Mapping::abduction(double *values, bool isIndex) {
    double flex = values[isIndex?4:11];
    double m = max(min(2000.0*sign(flex)*pow(abs(flex),4.0),1.0),-1.0);
    double mid = values[7];
    double d = 0.85*abs(flex-mid);
    double abd = values[isIndex?10:14];
    double theta = (isRight?1.0:-1.0)*(isIndex?1.0:-1.0)*(abd-d)*m;

    return theta;
/*
    //flexion angle
    double s_flex = sin(values[isIndex?4:11]);
    double c_flex = cos(values[isIndex?4:11]);

    //middle angle
    double s_mid = sin(values[7]);
    double c_mid = cos(values[7]);

    //abduction angle
    double abd = values[isIndex?10:14];
    abd = max(min(abd,PI/2.0),0.0);
    double c_abd = cos(abd);

    //alpha values
    double s_alpha = (isRight?1.0:-1.0)*(isIndex?1.0:-1.0)*sin(ALPHA);
    double c_alpha = cos(ALPHA);

    double P = s_mid;
    double Q = -s_alpha*c_mid;
    double H = hypot(P,Q);
    double R = -c_flex*c_alpha*c_mid+c_abd;

    double a = atan2(Q/H,P/H);

    double theta, c_b; 

    if (s_flex != 0.0) {
        c_b = max(min(R/(H*s_flex),1.0,-1.0);
    } else {
        c_b = sign(R);
    }
    theta = a + (isIndex?1:-1)*acos(c_b);

    return (adjust(theta));*/
}


int Mapping::sign(double x) {
    return ((x>0.0)-(x<0.0));
}


double Mapping::adjust(double theta) {
    if (abs(theta) <= PI) {
        return theta;
    } else {
        return (theta - sign(theta)*2.0*PI*floor(abs(theta)/(2.0*PI) + 0.5));
    }
}

