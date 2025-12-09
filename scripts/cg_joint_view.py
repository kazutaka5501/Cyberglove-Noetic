#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import argparse
import math
import os
import sys
import shutil
import rospy
from sensor_msgs.msg import JointState
from datetime import datetime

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
        # 端末をクリア（tmux/sshでもOKなやつ）
        sys.stdout.write("\033[2J\033[H")
        sys.stdout.flush()

    def _fmt_header_time(self, header):
        # ROS時刻→人間可読（ローカル）表示
        if header is None:
            return "-"
        secs = header.stamp.secs + header.stamp.nsecs * 1e-9
        # rospy.Time(0) の場合は未初期化のことがある
        if secs <= 0.0:
            return "-"
        dt = datetime.fromtimestamp(secs)
        return dt.strftime("%Y-%m-%d %H:%M:%S.%f")[:-3]

    def _print_table(self, msg: JointState):
        names = list(msg.name) if msg.name else []
        pos   = list(msg.position) if msg.position else []
        vel   = list(msg.velocity) if msg.velocity else []
        eff   = list(msg.effort)   if msg.effort   else []

        n = max(len(names), len(pos), len(vel), len(eff))

        # テーブルの見出し
        title = f"[{self.topic}]  msgs: seq={getattr(msg.header, 'seq', '-')}, stamp={self._fmt_header_time(msg.header)}"
        print(title)
        print("-" * min(self.term_width, max(60, len(title))))

        # 列ヘッダ
        print(f"{'Idx':>3}  {'Name':<24}  {'Pos(rad)':>10}  {'Pos(deg)':>10}  {'Vel':>10}  {'Eff':>10}")

        # 内容
        for i in range(n):
            nm  = names[i] if i < len(names) else "-"
            pr  = pos[i]   if i < len(pos)   else float('nan')
            pd  = pr * 180.0 / math.pi if math.isfinite(pr) else float('nan')
            vv  = vel[i]   if i < len(vel)   else float('nan')
            ee  = eff[i]   if i < len(eff)   else float('nan')

            def fmt(x):
                if isinstance(x, float):
                    if math.isfinite(x):
                        return f"{x:10.3f}"
                    else:
                        return f"{'':>10}"
                return f"{str(x):>10}"

            print(f"{i:>3}  {nm:<24}  {fmt(pr)}  {fmt(pd)}  {fmt(vv)}  {fmt(ee)}")

        print("-" * min(self.term_width, 80))
        print("ヒント: q で終了 / --hz で更新周期を変更 / --topic で対象トピックを変更")

    def spin(self):
        last_drawn_seq = None
        while not rospy.is_shutdown():
            if self.latest is not None:
                # 新しいメッセージが来たときだけ再描画（初期表示含む）
                cur_seq = getattr(self.latest.header, 'seq', None)
                if cur_seq != last_drawn_seq:
                    self._clear()
                    self._print_table(self.latest)
                    last_drawn_seq = cur_seq

            # キー入力で終了（非ブロッキング簡易版）
            if sys.stdin in select_readable():
                ch = sys.stdin.read(1)
                if ch.lower() == 'q':
                    break

            self.rate.sleep()

def select_readable():
    # 非ブロッキングでstdinをチェック（POSIX）
    import select
    r, _, _ = select.select([sys.stdin], [], [], 0)
    return r

def main():
    rospy.init_node("joint_state_viewer", anonymous=True)

    parser = argparse.ArgumentParser(description="Pretty viewer for sensor_msgs/JointState")
    parser.add_argument("--topic", default="/cg_joint_states",
                        help="JointState トピック名 (default: /cg_joint_states)")
    parser.add_argument("--hz", type=float, default=10.0,
                        help="画面更新の最大頻度 [Hz]（新規メッセージが来たときのみ描画）")
    args = parser.parse_args(rospy.myargv()[1:])

    # 端末からqで終了できるように生入力へ
    try:
        import termios, tty
        fd = sys.stdin.fileno()
        old_settings = termios.tcgetattr(fd)
        tty.setcbreak(fd)
        raw_mode = True
    except Exception:
        raw_mode = False

    try:
        viewer = JointStateViewer(args.topic, args.hz)
        viewer.spin()
    finally:
        # 端末設定を戻す
        if raw_mode:
            termios.tcsetattr(fd, termios.TCSADRAIN, old_settings)

if __name__ == "__main__":
    main()

