#include "bt_demo/say_hello.hpp"
#include <iostream>

BT::NodeStatus SayHello::tick()
{
    std::cout << "Hello from Behavior Tree!" << std::endl;
    return BT::NodeStatus::SUCCESS;
}