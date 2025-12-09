#include "mapping.h"
#include "serial_glove.h"
#include <string>
#include <ros/ros.h>
#include <sensor_msgs/JointState.h>

#define N 4        // averaging count
#define HOME_SAMPLES 40   // ホームポジション平均化サンプル数（約2秒）

int main(int argc, char** argv) {

    ros::init(argc, argv, "glove_publisher");
    ros::NodeHandle n;

    ros::Publisher joint_pub =
        n.advertise<sensor_msgs::JointState>("cg_joint_states", 1);

    ros::Publisher raw_joint_pub =
        n.advertise<sensor_msgs::JointState>("raw_cyberglove_joint_states", 1);

    ros::Rate loop_rate(20);

    sensor_msgs::JointState joint_state;
    sensor_msgs::JointState raw_joint_state;

    //------------------------------------------------------------
    // ★ 20 joints
    //------------------------------------------------------------
    const char *name[20] = {
        "joint_0","joint_1","joint_2","joint_3","joint_4",
        "joint_5","joint_6","joint_7","joint_8","joint_9",
        "joint_10","joint_11","joint_12","joint_13","joint_14",
        "joint_15","joint_16","joint_17","joint_18","joint_19"
    };

    double value[20];       // calibrated output(20ch)
    double raw[22];         // raw cyberglove(22ch)
    double tmp[22];         // averaging buffer
    double raw_corrected[22];
    double home_offset[22];

    //------------------------------------------------------------
    // ROS params
    //------------------------------------------------------------
    string tty, calibFile, side;
    int baud;

    n.param("/tty", tty, string("/dev/ttyUSB0"));
    n.param("/baud", baud, 115200);
    n.param("/side", side, string("right"));
    n.param("/calibFile", calibFile, string("calib.xml"));

    //------------------------------------------------------------
    // Open glove
    //------------------------------------------------------------
    ROS_INFO("Opening glove...");
    Cyberglove *glove = cgInitialize(tty.c_str(), baud);
    if (glove == NULL) {
        ROS_ERROR("Couldn't open glove at %s", tty.c_str());
        return 0;
    }
    ROS_INFO("Glove opened successfully");
    usleep(50000);

    //------------------------------------------------------------
    // Load Mapping
    //------------------------------------------------------------
    Mapping mapping;
    ROS_INFO("Loading calibration...");
    if (!mapping.init(calibFile, side)) {
        ROS_ERROR("Could not load calibration");
        return 0;
    }
    ROS_INFO("Calibration loaded");

    //------------------------------------------------------------
    // ★ ホームポジション計測（ここが重要）
    //------------------------------------------------------------
    ROS_INFO("Measuring CyberGlove HOME position...");
    for (int j = 0; j < 22; j++)
        home_offset[j] = 0.0;

    for (int i = 0; i < HOME_SAMPLES; i++) {
        cgReadValues(glove, raw);
        for (int j = 0; j < 22; j++) {
            home_offset[j] += raw[j];
        }
        loop_rate.sleep();
    }

    for (int j = 0; j < 22; j++) {
        home_offset[j] /= HOME_SAMPLES;
    }

    ROS_INFO("Home offset acquisition complete.");

    //------------------------------------------------------------
    // Main loop
    //------------------------------------------------------------
    while (ros::ok()) {

        //--------------------------------------------------------
        // Read raw + averaging
        //--------------------------------------------------------
        cgReadValues(glove, raw);
        for (int i = 1; i < N; i++) {
            cgReadValues(glove, tmp);
            for (int j = 0; j < 22; j++)
                raw[j] += tmp[j];
        }
        for (int j = 0; j < 22; j++)
            raw[j] /= N;

        //--------------------------------------------------------
        // ★ raw をホーム基準でゼロ補正
        //--------------------------------------------------------
        for (int j = 0; j < 22; j++) {
            raw_corrected[j] = raw[j] - home_offset[j];
        }

        //--------------------------------------------------------
        // map → calibrated 20ch
        //--------------------------------------------------------
        mapping.calibrate(raw_corrected, value);

        //--------------------------------------------------------
        // Publish calibrated (20 joints)
        //--------------------------------------------------------
        joint_state.header.stamp = ros::Time::now();
        joint_state.name.resize(20);
        joint_state.position.resize(20);

        for (int i = 0; i < 20; i++) {
            joint_state.name[i] = name[i];
            joint_state.position[i] = value[i];
        }

        //--------------------------------------------------------
        // ★ Publish corrected raw (22ch)
        //--------------------------------------------------------
        raw_joint_state.header.stamp = ros::Time::now();
        raw_joint_state.position.resize(22);
        for (int i = 0; i < 22; i++) {
            raw_joint_state.position[i] = raw_corrected[i];
        }

        //--------------------------------------------------------
        // Publish
        //--------------------------------------------------------
        joint_pub.publish(joint_state);
        raw_joint_pub.publish(raw_joint_state);

        loop_rate.sleep();
    }

    cgClose(glove);
    return 0;
}


