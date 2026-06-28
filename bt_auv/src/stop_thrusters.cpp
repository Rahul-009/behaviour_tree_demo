#include "bt_auv/stop_thrusters.hpp"

#include <iostream>

StopThrusters::StopThrusters(
    const std::string& name,
    const BT::NodeConfig& config)
: BT::StatefulActionNode(name, config),
  counter_(0)
{
}

BT::PortsList StopThrusters::providedPorts()
{
    return {};
}

BT::NodeStatus StopThrusters::onStart()
{
    std::cout
        << "Stopping thrusters"
        << std::endl;

    counter_ = 0;

    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus StopThrusters::onRunning()
{
    counter_++;
    std::cout << "Running.." << counter_ << std::endl;
    if(counter_ >= 5)
    {
        std::cout
            << "Thrusters stopped"
            << std::endl;

        return BT::NodeStatus::SUCCESS;
    }

    return BT::NodeStatus::RUNNING;
}

void StopThrusters::onHalted()
{
    std::cout
        << "Stopping thrusters halted"
        << std::endl;
}