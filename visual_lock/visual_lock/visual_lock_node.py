import rclpy
from rclpy.node import Node
import cv2
import numpy as np
import os

class VisualLockNode(Node):
    def __init__(self):
        super().__init__('visual_lock_node')
        
        # Point the code to your video file
        video_path = os.path.expanduser('~/auv_ws/src/visual_lock/visual_lock/test_video.mp4')
        self.cap = cv2.VideoCapture(video_path)
        
        # Set a timer to process frames at roughly 30 FPS
        self.timer = self.create_timer(0.033, self.process_frame)
        self.current_state = "INITIALIZING"
        self.get_logger().info("Visual Lock Node Started. Processing video...")

    def process_frame(self):
        ret, frame = self.cap.read()
        
        # If the video ends, loop it back to the beginning
        if not ret:
            self.cap.set(cv2.CAP_PROP_POS_FRAMES, 0)
            ret, frame = self.cap.read()
            
        height, width, _ = frame.shape
        third = width // 3
        
        # Step 1: Convert to HSV 
        hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)
        
        # Step 2: Create a mask for the color BLUE
        lower_blue = np.array([100, 150, 50])
        upper_blue = np.array([140, 255, 255])
        mask = cv2.inRange(hsv, lower_blue, upper_blue)
        
        # Step 3: Find the contours (edges) of the blue object
        contours, _ = cv2.findContours(mask, cv2.RETR_TREE, cv2.CHAIN_APPROX_SIMPLE)
        
        # Step 4: Calculate X-coordinate of the center 
        cx = -1
        if contours:
            largest_contour = max(contours, key=cv2.contourArea)
            if cv2.contourArea(largest_contour) > 500: # Ignore tiny specks of noise
                M = cv2.moments(largest_contour)
                if M["m00"] > 0:
                    cx = int(M["m10"] / M["m00"])
                    
        # Step 5: Finite State Machine & Filters [cite: 146-153]
        output_frame = frame.copy()
        new_state = ""
        
        if cx == -1:
            new_state = "LOST - SEARCHING"
            output_frame = cv2.bitwise_not(frame) # Negative filter
        elif cx < third:
            new_state = "LEFT - ALIGNING LEFT"
            gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)
            output_frame = cv2.cvtColor(gray, cv2.COLOR_GRAY2BGR) # Grayscale filter
        elif cx > 2 * third:
            new_state = "RIGHT - ALIGNING RIGHT"
            edges = cv2.Canny(frame, 100, 200)
            output_frame = cv2.cvtColor(edges, cv2.COLOR_GRAY2BGR) # Edge detection filter
        else:
            new_state = "CENTRE - LOCKED ON"
            output_frame = frame # Normal color feed
            
        # Log to terminal only when the state changes [cite: 154]
        if new_state != self.current_state:
            self.current_state = new_state
            self.get_logger().info(f"FSM State: {self.current_state}")
            
        # Display the video window
        cv2.imshow("AUV Visual Lock", output_frame)
        cv2.waitKey(1)

def main(args=None):
    rclpy.init(args=args)
    node = VisualLockNode()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()
    cv2.destroyAllWindows()

if __name__ == '__main__':
    main()
