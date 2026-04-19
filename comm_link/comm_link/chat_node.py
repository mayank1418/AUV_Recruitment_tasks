import rclpy
from rclpy.node import Node
from std_msgs.msg import String
import threading
import sys

class ChatNode(Node):
    def __init__(self, username):
        # We name the node dynamically based on the user
        super().__init__('chat_node_' + username.lower())
        self.username = username
        
        # Create a Publisher to send messages to the '/chat' topic
        self.publisher_ = self.create_publisher(String, '/chat', 10)
        
        # Create a Subscriber to listen to the '/chat' topic
        self.subscription = self.create_subscription(
            String,
            '/chat',
            self.listener_callback,
            10)

    def listener_callback(self, msg):
        # Only print the message if it's NOT from ourselves
        if not msg.data.startswith(f"[{self.username}]"):
            # ROS logger prints it nicely to the terminal
            self.get_logger().info(msg.data)

def get_keyboard_input(node):
    # This runs in the background waiting for you to type
    while rclpy.ok():
        try:
            user_text = input()
            if user_text:
                # Format the message as required: [Username]: message
                msg = String()
                msg.data = f"[{node.username}]: {user_text}"
                node.publisher_.publish(msg)
        except EOFError:
            break

def main(args=None):
    rclpy.init(args=args)
    
    # Grab the username from the terminal command
    if len(sys.argv) < 2:
        print("Error: Please provide a username.")
        print("Usage: ros2 run comm_link chat_node <Invictus or Hawcker>")
        return
        
    username = sys.argv[1]
    if username not in ["Invictus", "Hawcker"]:
        print("Error: Username must be either Invictus or Hawcker")
        return

    node = ChatNode(username)

    # Start the background thread for keyboard input
    input_thread = threading.Thread(target=get_keyboard_input, args=(node,), daemon=True)
    input_thread.start()

    # Keep the node running
    rclpy.spin(node)

    node.destroy_node()
    rclpy.shutdown()

if __name__ == '__main__':
    main()
