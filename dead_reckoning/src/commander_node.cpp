#include <iostream>
#include <string>
#include <thread>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class CommanderNode : public rclcpp::Node {
public:
    CommanderNode() : Node("commander_node") {
        // Publishes string commands to /cmd topic
        publisher_ = this->create_publisher<std_msgs::msg::String>("/cmd", 10);
        RCLCPP_INFO(this->get_logger(), "Commander ready! Type: 'forward', 'backward', 'turn left', or 'turn right'.");
        
        // Start background thread for terminal input
        input_thread_ = std::thread(&CommanderNode::read_input, this);
    }

private:
    void read_input() {
        std::string line;
        while (rclcpp::ok()) {
            std::getline(std::cin, line);
            if (!line.empty()) {
                auto msg = std_msgs::msg::String();
                msg.data = line;
                publisher_->publish(msg);
            }
        }
    }
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    std::thread input_thread_;
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<CommanderNode>());
    rclcpp::shutdown();
    return 0;
}
