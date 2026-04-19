# Task 1: The Comm-Link

## Objective
A ROS 2 package that allows two users to chat with each other over the `/chat` topic.

## How to Build
1. Navigate to the workspace root: `cd ~/auv_ws`
2. Build the package: `colcon build --packages-select comm_link`
3. Source the workspace: `source install/setup.bash`

## How to Run
Open two separate terminals and source the workspace in both.
* **Terminal 1:** `ros2 run comm_link chat_node Invictus`
* **Terminal 2:** `ros2 run comm_link chat_node Hawcker`

## Issues Faced
An indentation error was introduced in setup.py.Then I Fixed it by replacing
the entire contents of that file with a clean, perfectly formatted version that 
was provided by the Llm.
Also as this was my first project I didn't knew that where do we need to run the code.
So I first wrote my entire code in the terminal itself and forgot that python doesn't runs 
on terminal . Then I took some help online and created a python file to run the code.
The most significant issue was to keep asking the Llms about the commands to give as I am not very familiar 
with linux commands, but with time I  
