#!/usr/bin/env python3
import rospy
from sensor_msgs.msg import JointState

class LeapViewer:
    def __init__(self):
        rospy.init_node("leap_viewer", anonymous=True)
        rospy.Subscriber("/leaphand_node/cmd_allegro", JointState, self.callback)
        rospy.loginfo("LEAP Hand JointState Viewer started.")

    def callback(self, msg):
        print("\n================= LEAP Hand JointState =================")
        for i, (name, pos) in enumerate(zip(msg.name, msg.position)):
            print(f"[{i:02d}] {name:>10} : {pos: .3f}")
        print("========================================================\n")

if __name__ == "__main__":
    try:
        LeapViewer()
        rospy.spin()
    except rospy.ROSInterruptException:
        pass


