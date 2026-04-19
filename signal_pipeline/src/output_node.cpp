#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"

class OutputNode : public rclcpp::Node {
public:
  OutputNode() : Node("output_node") {
    subscription_ = this->create_subscription<std_msgs::msg::Int32>(
      "/processed_signal", 10, std::bind(&OutputNode::topic_callback, this, std::placeholders::_1));
  }

private:
  void topic_callback(const std_msgs::msg::Int32::SharedPtr msg) const {
    int final_result = msg->data + 10;
    RCLCPP_INFO(this->get_logger(), "Final Result: %d", final_result);
  }
  rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr subscription_;
};

int main(int argc, char * argv[]) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<OutputNode>());
  rclcpp::shutdown();
  return 0;
}
