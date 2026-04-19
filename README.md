# AUV Club Recruitment Tasks - Mayank

Hey! I'm Mayank. This repository contains my submissions for the AUV club software subsystem recruitment. 

### Task 1: The Chat System (Python)
I built a simple Publisher and Subscriber in Python. This helped me understand the absolute basics of how ROS 2 nodes talk to each other using standard string messages.

### Task 2: Signal Processing Pipeline (C++)
I stepped up to C++ for this one. I created a math pipeline with three nodes: a publisher spitting out numbers, a processor multiplying them by 5, and an output node adding 10. It was a great way to learn how to link multiple C++ nodes in a `CMakeLists.txt` file.

### Task 3: Dead Reckoning System (C++)
This is where it got challenging. I built a custom ROS 2 message called `BotPose` (containing X, Y, and a direction string). Then, I created a Commander node to take terminal inputs and a Navigator node that uses a Finite State Machine (FSM) to calculate the math and update my virtual submarine's coordinates on a grid.

### Task 4: Operation Visual Lock (Python & OpenCV)
For the final task, I used OpenCV to track a blue mug. Because WSL has strict security blocks on passing through built-in laptop webcams, I recorded a test video and fed that into my code instead. 
I built a State Machine that finds the center X-coordinate of the blue object using HSV color masking, and then applies different visual filters (Grayscale, Canny Edge, Negative) depending on where the mug is on the screen.

NOTE: I USED WSL INSTEAD OF VIRTUAL MACHINE OR DUAL BOOT, SO MY TASK 4 CODE VARRIES A BIT FROM ANY OTHER.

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
My biggest hurdle starting out was just understanding how the ROS 2 workspace functions. I kept getting 'package not found' errors because I didn't realize ROS 2 has amnesia—I kept forgetting that I had to run source install/setup.bash every single time I opened a new terminal!

## Task 2: Signal Processing Pipeline (C++)
**To Run:** Open three terminals, source the workspace, and run:
* `ros2 run signal_pipeline publisher_node`
* `ros2 run signal_pipeline processor_node`
* `ros2 run signal_pipeline output_node`

**Issues Faced:** The code itself wasn't too bad, but wrapping my head around how the nodes actually run was tricky. Figuring out that I needed to open three completely separate terminal windows at the exact same time just to get my publisher, processor, and output nodes talking to each other was a bit of a mental leap.

## Task 3: Dead Reckoning System
**To Run:** Open two terminals, source the workspace, and run:
* `ros2 run dead_reckoning commander_node`
* `ros2 run dead_reckoning navigator_node`
* Type 'forward', 'backward', 'turn left', or 'turn right' in the commander terminal.

**Issues Faced:** "I got hit with a massive wall of red CMake error text (Cannot find source file) when I tried to build this package. I spent a while staring at my CMakeLists.txt trying to find any error, only to realize I had completely forgotten to actually create the navigator_node.cpp file before compiling. Total rookie mistake!"

## Task 4: Operation Visual Lock
**To Run:** Source the workspace and run:
* `ros2 run visual_lock visual_lock_node`
* Note: This uses a pre-recorded video file (`test_video.mp4`) of a blue object to demonstrate the OpenCV filters and FSM logic without WSL camera passthrough issues.

**Issues Faced:** "This one was the final boss. First, because I’m using WSL, Windows strictly blocked Linux from accessing my Asus built-in webcam, so I had to pivot to feeding the code a pre-recorded video instead. Then, OpenCV kept throwing a cryptic AttributeError: 'NoneType' and crashing. It turned out Windows had secretly hidden the file extensions, so my file was actually named test_video.mp4.mp4! Once I used the Linux terminal to fix the file name, the computer vision finally locked on."

**Final Issues Faced:** "I also got completely stuck trying to upload my final code to GitHub. I got a remote origin already exists error and then found out GitHub doesn't even accept normal passwords in the Linux terminal anymore for security reasons. I had to learn how to generate a hidden Personal Access Token just to get my repository online!"
______________________________________________________________________________________________________________________________________________________

To be completely honest, before this weekend, I didn't have any experience with ROS 2 or WSL. But I spent the last few days diving deep into the documentation, tutorials, and a lot of debugging. I was even not very familiar with ubuntu linux and the basic commands to run linux, that was infact the biggest challenge for me to again and again google basics commands and list them, but it heleped a lot and slowly i got of hands on the command.
_Thanks for reviewing my code! I learned a massive amount through this and am looking forward to learning even more.

