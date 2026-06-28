#include "bt_auv/align_gate.hpp"

#include <iostream>

AlignGate::AlignGate(
    const std::string& name,
    const BT::NodeConfig& config)
: BT::StatefulActionNode(name, config),
  counter_(0)
{
}

BT::PortsList AlignGate::providedPorts()
{
    return {};
}

BT::NodeStatus AlignGate::onStart()
{
    std::cout
        << "Aligning with gate"
        << std::endl;

    counter_ = 0;

    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus AlignGate::onRunning()
{
    counter_++;

    std::cout << "Running.." << counter_ << std::endl;

    if(counter_ >= 3)
    {
        std::cout
            << "Gate aligned"
            << std::endl;

        return BT::NodeStatus::SUCCESS;
    }

    return BT::NodeStatus::RUNNING;
}

void AlignGate::onHalted()
{
    std::cout
        << "Align gate halted"
        << std::endl;
}