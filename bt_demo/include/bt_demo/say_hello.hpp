#pragma once

#include <behaviortree_cpp/action_node.h>

class SayHello : public BT::SyncActionNode
{
public:
    SayHello(const std::string & name,
             const BT::NodeConfig & config)
    : BT::SyncActionNode(name, config)
    {}

    static BT::PortsList providedPorts()
    {
        return {};
    }

    BT::NodeStatus tick() override;
};