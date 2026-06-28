#include "bt_demo/count_action.hpp"
#include <iostream>

CountAction::CountAction(
    const std::string & name,
    const BT::NodeConfig & config)
: BT::StatefulActionNode(name, config),
  counter_(0)
{

}

BT::PortsList CountAction::providedPorts()
{
    return {};
}

BT::NodeStatus CountAction::onStart()
{
    counter_ = 0;
    std::cout << "Counter started" << std::endl;
    return BT::NodeStatus::RUNNING;
}

BT::NodeStatus CountAction::onRunning()
{
    counter_++;

    std::cout << "Count = "
              << counter_
              << std::endl;

    if(counter_ >= 100)
    {
        return BT::NodeStatus::SUCCESS;
    }

    return BT::NodeStatus::RUNNING;
}

void CountAction::onHalted()
{
    std::cout << "Counter halted" << std::endl;
}