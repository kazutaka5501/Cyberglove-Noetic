#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import argparse
import math
import sys
import shutil
import rospy
from sensor_msgs.msg import JointState
from datetime import datetime
import select, termios, tty

class JointStateViewer:
    def __init__(self, topic, hz):
        self.topic = topic
        self.latest = None
        self.term_width = shutil.get_terminal_size((100, 20)).columns
        rospy.Subscriber(topic, JointState, self._cb, queue_size=1)
        self.rate = rospy.Rate(hz)

    def _cb(self, msg: JointState):
        self.latest = msg

    def _clear(self):
        sys.stdout.write("\033[2J\033[H")
        sys.stdout.flush()

    def _fmt_time(self, header):
        if not header:
            return "-"
        secs = header.stamp.secs + header.stamp.nsecs * 1e-9
        if secs <= 0:
            return "-"
        return datetime.fromtimestamp(secs).strftime("%H:%M:%S.%f")[:-3]

    def _print_table(self, msg: JointState):
        names = msg.name if msg.name else []
        pos = msg.position if msg.position else []
        n = max(len(names), len(pos))
        title = f"[{self.topic}]  seq={msg.header.seq if msg.header else '-'}  time={self._fmt_time(msg.header)}"
        print(title)
        print("-" * min(self.term_width, 80))
        print(f"{'Idx':>3}  {'Name':<20}  {'Pos(rad)':>10}  {'Pos(deg)':>10}")

        for i in range(n):
            nm = names[i] if i < len(names) else f"joint_{i}"
            pr = pos[i] if i < len(pos) else float('nan')
            pd = pr * 180.0 / math.pi if math.isfinite(pr) else float('nan')
            print(f"{i:>3}  {nm:<20}  {pr:10.3f}  {pd:10.1f}")

        print("-" * min(self.term_width, 80))
        print("Press 'q' to quit.")

    def spin(self):
        last_seq = None
        while not rospy.is_shutdown():
            if self.latest and (self.latest.header.seq != last_seq):
                self._clear()
                self._print_table(self.latest)
                last_seq = self.latest.header.seq

            # 'q'で終了
            if sys.stdin in select.select([sys.stdin], [], [], 0)[0]:
                ch = sys.stdin.read(1)
                if ch.lower() == 'q':
                    break

            self.rate.sleep()

def main():
    rospy.init_node("cyberglove_joint_viewer", anonymous=True)
    parser = argparse.ArgumentParser(description="View 22-joint CyberGlove JointState neatly")
    parser.add_argument("--topic", default="/raw_cyberglove_joint_states",
                        help="JointState topic (default: /raw_cyberglove_joint_states)")
    parser.add_argument("--hz", type=float, default=10.0, help="Refresh rate [Hz]")
    args = parser.parse_args(rospy.myargv()[1:])

    # 標準入力を非ブロッキングに設定
    fd = sys.stdin.fileno()
    old_settings = termios.tcgetattr(fd)
    tty.setcbreak(fd)

    try:
        viewer = JointStateViewer(args.topic, args.hz)
        viewer.spin()
    finally:
        termios.tcsetattr(fd, termios.TCSADRAIN, old_settings)

if __name__ == "__main__":
    main()


