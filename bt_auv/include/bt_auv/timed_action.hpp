#pragma once

#include <behaviortree_cpp/action_node.h>

class TimedAction : public BT::StatefulActionNode
{
public:

    TimedAction(
        const std::string& name,
        const BT::NodeConfig& config);

    static BT::PortsList providedPorts();

    BT::NodeStatus onStart() override;
    BT::NodeStatus onRunning() override;
    void onHalted() override;

private:

    int counter_;
};