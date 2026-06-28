#include <rclcpp/rclcpp.hpp>

#include <behaviortree_cpp/bt_factory.h>
#include <behaviortree_cpp/loggers/groot2_publisher.h>

#include "bt_auv/timed_action.hpp"
#include "bt_auv/emergency_stop.hpp"

int main(int argc,char** argv)
{
    rclcpp::init(argc,argv);

    BT::BehaviorTreeFactory factory;

    factory.registerNodeType<TimedAction>("TimedAction");
    factory.registerNodeType<EmergencyStop>("EmergencyStop");

    auto tree =
        factory.createTreeFromFile(
            "install/bt_auv/share/bt_auv/trees/test_gate.xml");

    BT::Groot2Publisher groot(tree);

    BT::NodeStatus status =
        BT::NodeStatus::RUNNING;

    while(rclcpp::ok() &&
          status == BT::NodeStatus::RUNNING)
    {
        status = tree.tickOnce();

        std::this_thread::sleep_for(
            std::chrono::seconds(1));
    }

    rclcpp::shutdown();

    return 0;
}