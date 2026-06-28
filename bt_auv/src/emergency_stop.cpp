#include "bt_auv/emergency_stop.hpp"

EmergencyStop::EmergencyStop(
    const std::string& name,
    const BT::NodeConfig& config)
: BT::ConditionNode(name, config)
{
}

BT::PortsList EmergencyStop::providedPorts()
{
    return {};
}

BT::NodeStatus EmergencyStop::tick()
{
    return BT::NodeStatus::FAILURE;
}