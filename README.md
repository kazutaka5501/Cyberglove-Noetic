# ✋ CyberGlove-Noetic (ROS1 Driver & Interface Package)

This repository provides a **ROS1 Noetic-compatible driver and interface layer for the CyberGlove**.  
It supports both **USB and Bluetooth** versions of CyberGlove devices to stream joint angles into ROS for:

- teleoperation of robotic hands (e.g., LEAP Hand)
- pose tracking and motion capture
- calibration and dexterous manipulation research

Tested environment:

- Ubuntu **20.04**
- ROS **Noetic**
- Python 3.8+

---

## 🚀 Features

- ✔️ **USB type & Bluetooth type fully supported**
- ✔️ Real-time CyberGlove → ROS joint states streaming
- ✔️ Per-finger joint flexion + abduction + wrist angles
- ✔️ Launch files included (plug-and-play for experiments)
- ✔️ Compatible with LEAP Hand teleoperation pipelines
- ✔️ Extendable C++/Python hybrid architecture

---

## 📦 Repository Structure

Cyberglove-Noetic/
│
├── include/
├── libcyberglove/
├── libpugixml/
├── model/
│
├── src/
│ └── cyberglove_node.cpp
│
├── scripts/
│ └── example_reader.py
│
├── launch/
│ └── cyberglove.launch
│
├── CMakeLists.txt
└── package.xml


---

## 🔧 Installation

```bash
cd ~/catkin_ws/src
git clone https://github.com/kazutaka5501/Cyberglove-Noetic.git
cd ~/catkin_ws
catkin_make
source ~/catkin_ws/devel/setup.bash

(Optional auto-load)

echo "source ~/catkin_ws/devel/setup.bash" >> ~/.bashrc
