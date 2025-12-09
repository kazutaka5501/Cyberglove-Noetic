/***************************************************************************
 *   Modified Cyberglove Mapping (20 Joint Output, Index = 4 joints)        *
 *   Full version by ChatGPT                                                *
 ***************************************************************************/

#ifndef MAPPING_H
#define MAPPING_H

#include "pugixml.hpp"
#include "str_convert.h"
#include <iostream>
#include <sstream>
#include <cstdlib>

using namespace std;
using namespace pugi;

class Mapping {
public:
    // initializes calibration variables from XML file
    bool init(string calib_file, string side);

    // calculates calibrated values (20 joints)
    void calibrate(double *raw, double *calib);

private:
    // true if calibration data was loaded correctly
    bool is_ok;

    // offset values (19 CyberGlove joints)
    double offset[19];

    // gain values (19 joints × 22 sensors)
    double gain[19][22];

    // lower limit values for 20 output joints
    double low[20];

    // upper limit values for 20 output joints
    double high[20];

    // glove side (true = right hand)
    bool isRight;

    // reads joint offset and gain from XML
    bool read_joint(xml_node *node, string joint_name,
                    double *offset, double *gain);

    // returns mapped abduction value
    double abduction(double *values, bool isIndex);

    // returns sign of x
    int sign(double x);

    // returns angle in [-PI, PI]
    double adjust(double theta);
};

#endif

