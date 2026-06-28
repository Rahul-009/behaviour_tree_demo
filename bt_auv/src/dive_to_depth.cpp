#include "bt_auv/dive_to_depth.hpp"

#include <chrono>
#include <cmath>

using namespace std::chrono_literals;

namespace bt_auv
{

DiveToDepth::DiveToDepth(
    const std::string &name,
    const BT::NodeConfiguration &config)
    : BT::StatefulActionNode(name, config)
{
    node_ = rclcpp::Node::make_shared("dive_to_depth_bt");

    // Publisher for stability controller setpoint
    setpoint_pub_ =
        node_->create_publisher<geometry_msgs::msg::Twist>(
            "/control/setpoint",
            10);

    // Subscriber for current depth
    depth_sub_ =
        node_->create_subscription<nav_msgs::msg::Odometry>(
            "/bar02/odom",
            10,
            std::bind(
                &DiveToDepth::depthCallback,
                this,
                std::placeholders::_1));
}

BT::PortsList DiveToDepth::providedPorts()
{
    return {
        BT::InputPort<double>("depth"),
        BT::InputPort<double>("tolerance", 0.10),
        BT::InputPort<double>("timeout", 30.0)
    };
}

BT::NodeStatus DiveToDepth::onStart()
{
    if (!getInput<double>("depth", target_depth_))
    {
        throw BT::RuntimeError(
            "DiveToDepth: missing required input [depth]");
    }

    getInput("tolerance", tolerance_);
    getInput("timeout", timeout_);

    received_depth_ = false;

    start_time_ = node_->now();

    publishSetpoint();

    RCLCPP_INFO(
        node_->get_logger(),
        "DiveToDepth started."
        " Target Depth = %.2f m",
        target_depth_);

    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus DiveToDepth::onRunning()
{
    rclcpp::spin_some(node_);

    // Keep publishing the desired setpoint.
    publishSetpoint();

    if (!received_depth_)
    {
        return BT::NodeStatus::RUNNING;
    }

    double error = std::abs(target_depth_ - current_depth_);

    if (error <= tolerance_)
    {
        RCLCPP_INFO(
            node_->get_logger(),
            "Target depth reached.");

        return BT::NodeStatus::SUCCESS;
    }

    double elapsed =
        (node_->now() - start_time_).seconds();

    if (elapsed > timeout_)
    {
        RCLCPP_ERROR(
            node_->get_logger(),
            "DiveToDepth timeout.");

        return BT::NodeStatus::FAILURE;
    }

    return BT::NodeStatus::RUNNING;
}

void DiveToDepth::onHalted()
{
    RCLCPP_WARN(
        node_->get_logger(),
        "DiveToDepth halted.");
}

void DiveToDepth::publishSetpoint()
{
    geometry_msgs::msg::Twist msg;

    // Desired stability targets
    msg.linear.z = target_depth_;

    msg.angular.x = 0.0;   // Roll target
    msg.angular.y = 0.0;   // Pitch target

    setpoint_pub_->publish(msg);
}

void DiveToDepth::depthCallback(
    const nav_msgs::msg::Odometry::SharedPtr msg)
{
    current_depth_ = msg->pose.pose.position.z;
    received_depth_ = true;
}

} // namespace bt_auv

BT_REGISTER_NODES(factory)
{
    factory.registerNodeType<bt_auv::DiveToDepth>(
        "DiveToDepth");
}