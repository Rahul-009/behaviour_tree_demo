#ifndef BT_AUV__DIVE_TO_DEPTH_HPP_
#define BT_AUV__DIVE_TO_DEPTH_HPP_

#include <behaviortree_cpp/action_node.h>

#include <rclcpp/rclcpp.hpp>

#include <geometry_msgs/msg/twist.hpp>
#include <nav_msgs/msg/odometry.hpp>

namespace bt_auv
{

class DiveToDepth : public BT::StatefulActionNode
{
public:
    DiveToDepth(
        const std::string &name,
        const BT::NodeConfiguration &config);

    static BT::PortsList providedPorts();

    BT::NodeStatus onStart() override;

    BT::NodeStatus onRunning() override;

    void onHalted() override;

private:

    /**
     * @brief Publish desired stability setpoint.
     *
     * linear.z  -> target depth (m)
     * angular.x -> target roll (rad)
     * angular.y -> target pitch (rad)
     */
    void publishSetpoint();

    /**
     * @brief Receive current depth from the pressure sensor.
     */
    void depthCallback(
        const nav_msgs::msg::Odometry::SharedPtr msg);

    //==========================
    // ROS
    //==========================

    rclcpp::Node::SharedPtr node_;

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr
        setpoint_pub_;

    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr
        depth_sub_;

    //==========================
    // BT Parameters
    //==========================

    double target_depth_{0.0};

    double tolerance_{0.10};

    double timeout_{30.0};

    //==========================
    // Vehicle State
    //==========================

    double current_depth_{0.0};

    bool received_depth_{false};

    //==========================
    // Timing
    //==========================

    rclcpp::Time start_time_;
};

} // namespace bt_auv

#endif // BT_AUV__DIVE_TO_DEPTH_HPP_