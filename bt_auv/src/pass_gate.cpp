#include "bt_auv/pass_gate.hpp"

#include <iostream>

PassGate::PassGate(
    const std::string& name,
    const BT::NodeConfig& config)
: BT::StatefulActionNode(name, config),
  counter_(0)
{
}

BT::PortsList PassGate::providedPorts()
{
    return {};
}

BT::NodeStatus PassGate::onStart()
{
    std::cout
        << "Passing through gate"
        << std::endl;

    counter_ = 0;

    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus PassGate::onRunning()
{
    counter_++;
    std::cout << "Running.." << counter_ << std::endl;
    if(counter_ >= 3)
    {
        std::cout
            << "Gate passed"
            << std::endl;

        return BT::NodeStatus::SUCCESS;
    }

    return BT::NodeStatus::RUNNING;
}

void PassGate::onHalted()
{
    std::cout
        << "Pass gate halted"
        << std::endl;
}