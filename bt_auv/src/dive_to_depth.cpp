#include "bt_auv/dive_to_depth.hpp"

#include <iostream>

DiveToDepth::DiveToDepth(
    const std::string& name,
    const BT::NodeConfig& config)
: BT::StatefulActionNode(name, config),
  counter_(0)
{
}

BT::PortsList DiveToDepth::providedPorts()
{
    return {};
}

BT::NodeStatus DiveToDepth::onStart()
{
    std::cout
        << "Diving to start depth"
        << std::endl;

    counter_ = 0;

    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus DiveToDepth::onRunning()
{
    counter_++;
    std::cout << "Running.." << counter_ << std::endl;
    if(counter_ >= 3)
    {
        std::cout
            << "Depth reached"
            << std::endl;

        return BT::NodeStatus::SUCCESS;
    }

    return BT::NodeStatus::RUNNING;
}

void DiveToDepth::onHalted()
{
    std::cout
        << "Dive halted"
        << std::endl;
}