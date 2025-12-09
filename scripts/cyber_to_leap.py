#!/usr/bin/env python3
import rospy
from sensor_msgs.msg import JointState

class CyberToLeapTeleop:
    def __init__(self):
        rospy.init_node("cyber_to_leap")

        self.pub_hand = rospy.Publisher("/leaphand_node/cmd_allegro", JointState, queue_size=1)
        rospy.Subscriber("/raw_cyberglove_joint_states", JointState, self.callback)

        # LEAP Hand 16関節
        self.leap_joint_names = [f"joint_{i}" for i in range(16)]

        # CyberGlove → LEAP Hand マッピングとスケーリング
        self.mapping = {
            # CyberGlove 0~3 → LEAP 8~11 (動きを強調)
            0:  (9, 4.0, 0.0),
            1:  (8, 1.0, 0.0),
            2:  (10,1.5, 0.0),
            3:  (11,2.0, 0.0),

            4:  (5, 4.0, 0.0),
            5:  (4, 1.0, 0.0),
            6:  (6, 1.0, 0.0),
            7:  (7, 1.0, 0.0),

            # CyberGlove 8~11 → LEAP 0~3 (動きを強調)
            8:  (1, 4.0, 0.0),
            9:  (0, 3.0, 0.0),
            10: (2, 1.0, 0.0),
            11: (3, 1.0, 0.0),

            12: (12,1.0, 0.0),
            13: (13,2.0, 0.0),
            14: (14,2.0, 0.0),
            15: (15,1.5, 0.0)
        }

        rospy.loginfo("CyberGlove → LEAP Hand teleop (dynamic, remapped) started.")

    def callback(self, msg):
        leap_msg = JointState()
        leap_msg.header.stamp = rospy.Time.now()
        leap_msg.name = self.leap_joint_names
        leap_msg.position = [0.0]*16

        for i, name in enumerate(msg.name):
            if i in self.mapping:
                idx, scale, offset = self.mapping[i]
                leap_msg.position[idx] = msg.position[i] * scale + offset

        self.pub_hand.publish(leap_msg)

if __name__ == "__main__":
    try:
        node = CyberToLeapTeleop()
        rospy.spin()
    except rospy.ROSInterruptException:
        pass

