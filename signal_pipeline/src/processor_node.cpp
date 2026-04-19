#include <memory>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32.hpp"

class ProcessorNode : public rclcpp::Node {
public:
  ProcessorNode() : Node("processor_node") {
    publisher_ = this->create_publisher<std_msgs::msg::Int32>("/processed_signal", 10);
    subscription_ = this->create_subscription<std_msgs::msg::Int32>(
      "/raw_signal", 10, std::bind(&ProcessorNode::topic_callback, this, std::placeholders::_1));
  }

private:
  void topic_callback(const std_msgs::msg::Int32::SharedPtr msg) const {
    auto processed_msg = std_msgs::msg::Int32();
    processed_msg.data = msg->data * 5;
    publisher_->publish(processed_msg);
  }
  rclcpp::Subscription<std_msgs::msg::Int32>::SharedPtr subscription_;
  rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr publisher_;
};

int main(int argc, char * argv[]) {
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<ProcessorNode>());
  rclcpp::shutdown();
  return 0;
}
