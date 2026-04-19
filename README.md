# AUV Club Recruitment Tasks - Mayank

Hey! I'm Mayank. This repository contains my submissions for the AUV club software recruitment. 

### Task 1: The Chat System (Python)
I built a simple Publisher and Subscriber in Python. This helped me understand the absolute basics of how ROS 2 nodes talk to each other using standard string messages.

### Task 2: Signal Processing Pipeline (C++)
I stepped up to C++ for this one. I created a math pipeline with three nodes: a publisher spitting out numbers, a processor multiplying them by 5, and an output node adding 10. It was a great way to learn how to link multiple C++ nodes in a `CMakeLists.txt` file.

### Task 3: Dead Reckoning System (C++)
This is where it got challenging. I built a custom ROS 2 message called `BotPose` (containing X, Y, and a direction string). Then, I created a Commander node to take terminal inputs and a Navigator node that uses a Finite State Machine (FSM) to calculate the math and update my virtual submarine's coordinates on a grid.

### Task 4: Operation Visual Lock (Python & OpenCV)
For the final task, I used OpenCV to track a blue mug. Because WSL has strict security blocks on passing through built-in laptop webcams, I recorded a test video and fed that into my code instead. 
I built a State Machine that finds the center X-coordinate of the blue object using HSV color masking, and then applies different visual filters (Grayscale, Canny Edge, Negative) depending on where the mug is on the screen.

_______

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
______________________________________________________________________________________________________________________________________________________

To be completely honest, before this weekend, I didn't have any experience with ROS 2 or WSL. But I spent the last few days diving deep into the documentation, tutorials, and a lot of debugging. I was even not very familiar with ubuntu linux and the basic commands to run linux, that was infact the biggest challenge for me to again and again google basics commands and list them, but it heleped a lot and slowly i got of hands on the command.
_Thanks for reviewing my code! I learned a massive amount through this and am looking forward to learning even more.

