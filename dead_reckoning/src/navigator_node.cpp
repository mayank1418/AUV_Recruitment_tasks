#include <string>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "auv_interfaces/msg/bot_pose.hpp" // Our custom message!

// Finite State Machine: The 4 directional states
enum class Direction { NORTH, EAST, SOUTH, WEST };

class NavigatorNode : public rclcpp::Node {
public:
    NavigatorNode() : Node("navigator_node"), current_dir_(Direction::NORTH), x_(0.0), y_(0.0) {
        publisher_ = this->create_publisher<auv_interfaces::msg::BotPose>("/bot_pose", 10);
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "/cmd", 10, std::bind(&NavigatorNode::cmd_callback, this, std::placeholders::_1));
        RCLCPP_INFO(this->get_logger(), "Navigator ready. Starting at (0,0) facing North.");
    }

private:
    void cmd_callback(const std_msgs::msg::String::SharedPtr msg) {
        std::string cmd = msg->data;
        
        // State Machine transitions based on commands
        if (cmd == "turn right") {
            current_dir_ = static_cast<Direction>((static_cast<int>(current_dir_) + 1) % 4);
        } else if (cmd == "turn left") {
            current_dir_ = static_cast<Direction>((static_cast<int>(current_dir_) + 3) % 4);
        } else if (cmd == "forward") {
            move(1.0);
        } else if (cmd == "backward") {
            move(-1.0);
        } else {
            RCLCPP_WARN(this->get_logger(), "Invalid command. Try: forward, backward, turn left, turn right");
            return;
        }
        publish_pose();
    }

    void move(float step) {
        // Logic changes based on the current FSM State
        switch (current_dir_) {
            case Direction::NORTH: y_ += step; break;
            case Direction::EAST:  x_ += step; break;
            case Direction::SOUTH: y_ -= step; break;
            case Direction::WEST:  x_ -= step; break;
        }
    }

    std::string get_direction_string() {
        switch (current_dir_) {
            case Direction::NORTH: return "North";
            case Direction::EAST:  return "East";
            case Direction::SOUTH: return "South";
            case Direction::WEST:  return "West";
            default: return "Unknown";
        }
    }

    void publish_pose() {
        auto pose_msg = auv_interfaces::msg::BotPose();
        pose_msg.x = x_;
        pose_msg.y = y_;
        pose_msg.facing_direction = get_direction_string();
        
        publisher_->publish(pose_msg);
        RCLCPP_INFO(this->get_logger(), "Moved! Location: [X: %.1f, Y: %.1f] | Facing: %s", 
                    pose_msg.x, pose_msg.y, pose_msg.facing_direction.c_str());
    }

    Direction current_dir_;
    float x_;
    float y_;
    rclcpp::Publisher<auv_interfaces::msg::BotPose>::SharedPtr publisher_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<NavigatorNode>());
    rclcpp::shutdown();
    return 0;
}
