#include "bt_auv/timed_action.hpp"

#include <iostream>

TimedAction::TimedAction(
    const std::string& name,
    const BT::NodeConfig& config)
: BT::StatefulActionNode(name, config),
  counter_(0)
{
}

BT::PortsList TimedAction::providedPorts()
{
    return {
        BT::InputPort<std::string>("message")
    };
}

BT::NodeStatus TimedAction::onStart()
{
    counter_ = 0;

    auto msg =
        getInput<std::string>("message");

    std::cout << "\nSTART: "
              << msg.value()
              << std::endl;

    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus TimedAction::onRunning()
{
    counter_++;

    std::cout
        << "Running... "
        << counter_
        << std::endl;

    if(counter_ >= 3)
    {
        return BT::NodeStatus::SUCCESS;
    }

    return BT::NodeStatus::RUNNING;
}

void TimedAction::onHalted()
{
    std::cout
        << "HALTED!"
        << std::endl;
}