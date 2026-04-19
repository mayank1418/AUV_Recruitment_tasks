# AUV Software Recruitment Tasks

This repository contains all 4 tasks for the AUV Software Subsystem recruitment.

## Workspace Build Instructions
1. Navigate to the workspace root: `cd ~/auv_ws`
2. Build the workspace: `colcon build`
3. Source the setup file: `source install/setup.bash`

---

## Task 1: The Comm-Link
**To Run:** Open two terminals, source the workspace, and run:
* `ros2 run comm_link chat_node Invictus`
* `ros2 run comm_link chat_node Hawcker`

**Issues Faced:** * Had a typo in `setup.py` during compilation, which was fixed by properly formatting the entry points and package configuration.

## Task 2: Signal Processing Pipeline (C++)
**To Run:** Open three terminals, source the workspace, and run:
* `ros2 run signal_pipeline publisher_node`
* `ros2 run signal_pipeline processor_node`
* `ros2 run signal_pipeline output_node`

**Issues Faced:** * Had a typo in `setup.py` during compilation, which was fixed by properly formatting the entry point>

## Task 3: Dead Reckoning System
**To Run:** Open two terminals, source the workspace, and run:
* `ros2 run dead_reckoning commander_node`
* `ros2 run dead_reckoning navigator_node`
* Type 'forward', 'backward', 'turn left', or 'turn right' in the commander terminal.

**Issues Faced:** * Had a typo in `setup.py` during compilation, which was fixed by properly formatting the entry point>

## Task 4: Operation Visual Lock
**To Run:** Source the workspace and run:
* `ros2 run visual_lock visual_lock_node`
* Note: This uses a pre-recorded video file (`test_video.mp4`) of a blue object to demonstrate the OpenCV filters and FSM logic without WSL camera passthrough issues.

**Issues Faced:** * Had a typo in `setup.py` during compilation, which was fixed by properly formatting the entry point>

