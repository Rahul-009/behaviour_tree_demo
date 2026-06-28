#include <chrono>
#include <thread>

#include <rclcpp/rclcpp.hpp>

#include <behaviortree_cpp/bt_factory.h>
#include <behaviortree_cpp/loggers/groot2_publisher.h>

#include "bt_auv/dive_to_depth.hpp"
#include "bt_auv/locate_gate.hpp"
#include "bt_auv/align_gate.hpp"
#include "bt_auv/pass_gate.hpp"
#include "bt_auv/stop_thrusters.hpp"

int main(int argc,char** argv)
{
    rclcpp::init(argc,argv);

    BT::BehaviorTreeFactory factory;

    factory.registerNodeType<DiveToDepth>("DiveToDepth");
    factory.registerNodeType<LocateGate>("LocateGate");
    factory.registerNodeType<AlignGate>("AlignGate");
    factory.registerNodeType<PassGate>("PassGate");
    factory.registerNodeType<StopThrusters>("StopThrusters");

    auto tree =
        factory.createTreeFromFile(
            "install/bt_auv/share/bt_auv/trees/gate.xml");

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