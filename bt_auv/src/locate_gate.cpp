#include "bt_auv/locate_gate.hpp"

#include <iostream>

LocateGate::LocateGate(
    const std::string& name,
    const BT::NodeConfig& config)
: BT::StatefulActionNode(name, config),
  counter_(0)
{
}

BT::PortsList LocateGate::providedPorts()
{
    return {};
}

BT::NodeStatus LocateGate::onStart()
{
    std::cout
        << "Searching for gate"
        << std::endl;

    counter_ = 0;

    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus LocateGate::onRunning()
{
    counter_++;
    std::cout << "Running.." << counter_ << std::endl;
    if(counter_ >= 5)
    {
        std::cout
            << "Gate detected"
            << std::endl;

        return BT::NodeStatus::SUCCESS;
    }

    return BT::NodeStatus::RUNNING;
}

void LocateGate::onHalted()
{
    std::cout
        << "Search halted"
        << std::endl;
}