#pragma once

#include <behaviortree_cpp/condition_node.h>

class EmergencyStop :
    public BT::ConditionNode
{
public:

    EmergencyStop(
        const std::string& name,
        const BT::NodeConfig& config);

    static BT::PortsList providedPorts();

    BT::NodeStatus tick() override;
};