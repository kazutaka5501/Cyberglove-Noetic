#!/usr/bin/env python3
import rospy
from sensor_msgs.msg import JointState

class GloveViewer:
    def __init__(self):
        rospy.init_node("glove_viewer", anonymous=True)
        rospy.Subscriber("/joint_states", JointState, self.callback)
        rospy.loginfo("CyberGlove JointState Viewer started.")

    def callback(self, msg):
        print("\n================= CyberGlove JointState =================")
        for i, (name, pos) in enumerate(zip(msg.name, msg.position)):
            print(f"[{i:02d}] {name:>10} : {pos: .3f}")
        print("==========================================================\n")

if __name__ == "__main__":
    try:
        GloveViewer()
        rospy.spin()
    except rospy.ROSInterruptException:
        pass

