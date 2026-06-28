#pragma once

#include <behaviortree_cpp/action_node.h>

class LocateGate :
    public BT::StatefulActionNode
{
public:

    LocateGate(
        const std::string& name,
        const BT::NodeConfig& config);

    static BT::PortsList providedPorts();

    BT::NodeStatus onStart() override;
    BT::NodeStatus onRunning() override;
    void onHalted() override;

private:

    int counter_;
};